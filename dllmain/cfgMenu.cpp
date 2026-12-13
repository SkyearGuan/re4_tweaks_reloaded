#include <iostream>
#include "dllmain.h"
#include "resource.h"
#include "Patches.h"
#include "Settings.h"
#include "imgui.h"
#include "ImGuiI18n.h"
#include "ImGuiI18nFilter.h"
#include "imgui\misc\cpp\imgui_stdlib.h"
#include "input.hpp"
#include "ConsoleWnd.h"
#include <FAhashes.h>
#include "Utils.h"
#include "UI_DebugWindows.h"
#include <winhttp.h>
#include <shellapi.h>

extern std::vector<UI_Window*> DebugWindows; // EndSceneHook.cpp
#include "UI_Utility.h"
#include "Trainer.h"
#include "AudioTweaks.h"
#include "HUDTweaks.h"
#include "../dxvk/src/config.h"

bool bCfgMenuOpen = false;
bool NeedsToRestart = false;
bool bWaitingForHotkey = false;
bool bPauseGameWhileInCfgMenu = true;

int iGCBlurMode = 0;

float fLaserColorPicker[3]{ 0.0f, 0.0f, 0.0f };

ImVec2 PrevRightColumnPos;
ImVec2 PrevLeftColumnPos;

int MenuTipTimer = 500; // cfgMenu tooltip timer

std::string cfgMenuTitle = "RE4 Tweaks Reloaded";

std::vector<uint32_t> cfgMenuCombo;

void PauseGame(bool setPaused)
{
	static bool stopFlagsBackedUp = false;
	static int stopFlagsBackup = -1;

	// Disable pausing when not needed or when pausing would casue issues
	bool disable =
		!PlayerPtr() ||
		SubScreenWk->open_flag_2C != 0 ||
		OptionOpenFlag() ||
		GlobalPtr()->playerHpCur_4FB4 == 0 ||
		GlobalPtr()->subHpCur_4FB8 == 0 ||
		EvtMgr->IsAliveEvt(EvtMgr->NowExeEvtName_1C, 0, AliveEvtType::AliveEvtTypeNormal);

	if (disable)
		return;

	if (setPaused && !stopFlagsBackedUp)
	{
		stopFlagsBackup = GlobalPtr()->flags_STOP_0_170[0];
		stopFlagsBackedUp = true;
		GlobalPtr()->flags_STOP_0_170[0] = 0xBFFFFF3F; // Same flags the game sets during its pause screen minus SPF_ID_SYSTEM 
	}
	else if (!setPaused && stopFlagsBackedUp)
	{
		GlobalPtr()->flags_STOP_0_170[0] = stopFlagsBackup;
		stopFlagsBackedUp = false;
	}
}

bool ParseConfigMenuKeyCombo(std::string_view in_combo)
{
	if (in_combo.empty())
		return false;

	cfgMenuCombo.clear();
	cfgMenuCombo = re4t::cfg->ParseKeyCombo(in_combo);

	pInput->register_hotkey({ []() {
		bCfgMenuOpen = !bCfgMenuOpen;

		// Pause game while cfgMenu is open
		PauseGame(bCfgMenuOpen && bPauseGameWhileInCfgMenu);
	}, &cfgMenuCombo });

	return cfgMenuCombo.size() > 0;
}

// ─────────────────────────────────────────────────────────────────────────────
// About 页：版本信息、更新检查、仓库链接
// ─────────────────────────────────────────────────────────────────────────────
#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "shell32.lib")

static const wchar_t* kAboutRepoUrl     = L"https://github.com/SkyearGuan/re4_tweaks_reloaded";
static const wchar_t* kAboutIssuesUrl   = L"https://github.com/SkyearGuan/re4_tweaks_reloaded/issues";
static const wchar_t* kAboutReleasesUrl = L"https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest";

enum class UpdateCheckState { Idle, Newer, Current, Failed };

static UpdateCheckState eUpdateCheck = UpdateCheckState::Idle;
static std::string sLatestReleaseTag;
static bool bOpenUpdatePopup = false;

static void About_OpenUrl(const wchar_t* url)
{
	ShellExecuteW(nullptr, L"open", url, nullptr, nullptr, SW_SHOWNORMAL);
}

static bool About_IsNewerTag(const std::string& tag)
{
	const char* p = tag.c_str();
	while (*p != 0 && (*p < '0' || *p > '9'))
		p++;

	int iMajor = 0, iMinor = 0, iPatch = 0;
	if (sscanf_s(p, "%d.%d.%d", &iMajor, &iMinor, &iPatch) < 1)
		return false;

	if (iMajor != APP_MAJOR) return iMajor > APP_MAJOR;
	if (iMinor != APP_MINOR) return iMinor > APP_MINOR;
	return iPatch > APP_BUILDNUMBER;
}

static HINTERNET About_OpenSession()
{
	HINTERNET hSession = WinHttpOpen(L"RE4-Tweaks-Reloaded/" APP_VERSION,
		WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
	if (hSession == nullptr)
		hSession = WinHttpOpen(L"RE4-Tweaks-Reloaded/" APP_VERSION,
			WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
	if (hSession == nullptr)
		return nullptr;

	// 连不上就早点放弃，别让菜单卡住；接收阶段给宽一点，国内线路握手慢
	WinHttpSetTimeouts(hSession, 5000, 5000, 6000, 6000);

	// 老系统默认可能还允许 TLS1.0，GitHub 只认 1.2+
	DWORD dwProtocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_2;
	WinHttpSetOption(hSession, WINHTTP_OPTION_SECURE_PROTOCOLS, &dwProtocols, sizeof(dwProtocols));

	return hSession;
}

// 从响应体里的 "tag_name":"vX.Y.Z" 取版本号
static std::string About_ParseTagFromJson(const std::string& body)
{
	size_t iKey = body.find("\"tag_name\"");
	if (iKey == std::string::npos)
		return std::string();

	size_t iColon = body.find(':', iKey);
	if (iColon == std::string::npos)
		return std::string();

	size_t iBegin = body.find('"', iColon);
	if (iBegin == std::string::npos)
		return std::string();

	size_t iEnd = body.find('"', iBegin + 1);
	if (iEnd == std::string::npos || iEnd <= iBegin + 1)
		return std::string();

	return body.substr(iBegin + 1, iEnd - iBegin - 1);
}

// 把 https://github.com/<owner>/<repo>/releases/tag/vX.Y.Z 里的 tag 抠出来
static std::string About_ParseTagFromLocation(const std::wstring& location)
{
	std::string s(location.begin(), location.end());
	size_t iTag = s.find("/releases/tag/");
	if (iTag == std::string::npos)
		return std::string();
	iTag += strlen("/releases/tag/");
	size_t iEnd = s.find_first_of("?#", iTag);
	return s.substr(iTag, (iEnd == std::string::npos) ? std::string::npos : iEnd - iTag);
}

static bool About_QueryApi(const wchar_t* wszHost, const wchar_t* wszPath, int nPort, std::string& sOut)
{
	bool bOk = false;
	HINTERNET hSession = About_OpenSession();
	if (hSession == nullptr)
		return false;

	HINTERNET hConnect = WinHttpConnect(hSession, wszHost, (INTERNET_PORT)nPort, 0);
	HINTERNET hRequest = (hConnect != nullptr)
		? WinHttpOpenRequest(hConnect, L"GET", wszPath, nullptr, WINHTTP_NO_REFERER,
			WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE)
		: nullptr;

	if (hRequest != nullptr)
	{
		WinHttpAddRequestHeaders(hRequest,
			L"User-Agent: RE4-Tweaks-Reloaded\r\nAccept: application/vnd.github+json, */*\r\n",
			(DWORD)-1, WINHTTP_ADDREQ_FLAG_ADD);

		// 不自动跟随 302：github.com/releases/latest 靠 Location 告诉我们是哪个 tag，
		// 跟着跳到页面反而拿不到版本号
		DWORD dwDisableRedirects = WINHTTP_DISABLE_REDIRECTS;
		WinHttpSetOption(hRequest, WINHTTP_OPTION_DISABLE_FEATURE, &dwDisableRedirects, sizeof(dwDisableRedirects));

		if (WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) != FALSE
			&& WinHttpReceiveResponse(hRequest, nullptr) != FALSE)
		{
			DWORD dwStatus = 0;
			DWORD dwSize = sizeof(dwStatus);
			WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
				WINHTTP_HEADER_NAME_BY_INDEX, &dwStatus, &dwSize, WINHTTP_NO_HEADER_INDEX);

			if (dwStatus == 200)
			{
				std::string sBody;
				char aBuf[4096];
				DWORD dwRead = 0;
				while (WinHttpReadData(hRequest, aBuf, sizeof(aBuf), &dwRead) != FALSE && dwRead > 0)
					sBody.append(aBuf, dwRead);

				sOut = About_ParseTagFromJson(sBody);

				if (sOut.empty())
				{
					// 页面里 <link rel="canonical" href=".../releases/tag/vX.Y.Z">
					size_t iTag = sBody.find("/releases/tag/");
					if (iTag != std::string::npos)
					{
						iTag += strlen("/releases/tag/");
						size_t iStop = sBody.find_first_of("\"?# ", iTag);
						sOut = sBody.substr(iTag, (iStop == std::string::npos) ? std::string::npos : iStop - iTag);
					}
				}

				bOk = !sOut.empty();
			}
			else if (dwStatus == 301 || dwStatus == 302 || dwStatus == 307 || dwStatus == 308)
			{
				wchar_t aLocation[1024] = {};
				DWORD dwLen = sizeof(aLocation);
				if (WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_LOCATION, WINHTTP_HEADER_NAME_BY_INDEX,
						aLocation, &dwLen, WINHTTP_NO_HEADER_INDEX) != FALSE)
				{
					sOut = About_ParseTagFromLocation(aLocation);
					bOk = !sOut.empty();
				}
			}

			if (!bOk)
				spd::log()->warn("update check: HTTP {0} from {1}", dwStatus, WstrToStr(wszHost));
		}
		else
			spd::log()->warn("update check: request to {0} failed (Win32 error {1})", WstrToStr(wszHost), (int)GetLastError());

		WinHttpCloseHandle(hRequest);
	}
	else
		spd::log()->warn("update check: cannot open request for {0}", WstrToStr(wszHost));

	if (hConnect != nullptr)
		WinHttpCloseHandle(hConnect);
	WinHttpCloseHandle(hSession);

	return bOk;
}

// 先问 API（拿到的是 "latest release"，预发布版本不会算进来）；
// API 被墙或限流时退一步读 github.com 的 302 跳转，两条都失败才算连不上
static bool About_FetchLatestTag(std::string& sOut)
{
	if (About_QueryApi(L"github.com", L"/SkyearGuan/re4_tweaks_reloaded/releases/latest", 443, sOut))
		return true;

	// 未登录的 GitHub API 每小时只有 60 次配额，常常直接 403，所以只当后备
	if (About_QueryApi(L"api.github.com", L"/repos/SkyearGuan/re4_tweaks_reloaded/releases/latest", 443, sOut))
		return true;

	return false;
}

static void About_RenderUpdatePopup()
{
	if (bOpenUpdatePopup)
	{
		ImGui::OpenPopup("##update_popup");
		bOpenUpdatePopup = false;
	}

	ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
	if (ImGui::BeginPopupModal("##update_popup", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		const float dpi = esHook._cur_monitor_dpi;

		ImGui::Text(TrPlain("Update Available"));
		ImGui::Dummy(ImVec2(0, 6 * dpi));
		ImGui::Separator();
		ImGui::Dummy(ImVec2(0, 8 * dpi));

		ImGui::TextWrapped(TrPlain("A newer version is available: %s"), sLatestReleaseTag.c_str());
		ImGui::Dummy(ImVec2(0, 4 * dpi));
		ImGui::TextDisabled(TrPlain("You are running version %s."), APP_VERSION);

		ImGui::Dummy(ImVec2(0, 12 * dpi));

		if (ImGui::Button(ImGuiI18n_IconLabel(ICON_FA_DOWNLOAD, "Download"), ImVec2(150 * dpi, 0)))
		{
			About_OpenUrl(kAboutReleasesUrl);
			ImGui::CloseCurrentPopup();
		}

		ImGui::SetItemDefaultFocus();
		ImGui::SameLine(0, 10 * dpi);
		if (ImGui::Button(TrPlain("Later"), ImVec2(150 * dpi, 0)))
			ImGui::CloseCurrentPopup();

		ImGui::EndPopup();
	}
}

static void About_RenderUI()
{
	const float dpi = esHook._cur_monitor_dpi;
	const float fIndent  = 6 * dpi;
	const float fGap     = 14 * dpi;   // 段落之间
	const float fSmallGap = 6 * dpi;   // 段落之内
	const float fBtnWidth = 176 * dpi;
	const float fBtnHeight = 32 * dpi;

	// 左列标签宽度按当前语言的实际文字量算，别写死 76dp：
	// 韩语「원본 프로젝트」、德语「Originalprojekt」都比英文长得多，写死会压到右列的值上。
	float fLabelWidth = 76 * dpi;
	{
		const char* aLabels[3] = { TrPlain("Author"), TrPlain("License"), TrPlain("Upstream") };
		float fMaxLabelW = 0.0f;
		for (const char* szLabel : aLabels)
		{
			const float fLabelW = ImGui::CalcTextSize(szLabel).x;
			if (fLabelW > fMaxLabelW)
				fMaxLabelW = fLabelW;
		}

		if (fMaxLabelW + 16 * dpi > fLabelWidth)
			fLabelWidth = fMaxLabelW + 16 * dpi;
	}

	ImGui::Dummy(ImVec2(0, 6 * dpi));

	ImGui::SetCursorPosX(fIndent);
	ImGui::Text("RE4 Tweaks Reloaded");
	ImGui::SameLine(0, 10 * dpi);
	ImGui::TextDisabled(TrPlain("Version %s"), APP_VERSION);

	ImGui::Dummy(ImVec2(0, fSmallGap));
	ImGui::SetCursorPosX(fIndent);
	ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + ImGui_PageWidth() - 12 * dpi);
	ImGui_DescWrapped("An independent continuation of re4_tweaks 1.9.1, with a localized interface for the UHD port of Resident Evil 4.");
	ImGui::PopTextWrapPos();

	ImGui::Dummy(ImVec2(0, fGap));
	ImGui::Separator();
	ImGui::Dummy(ImVec2(0, fGap));

	// ── 信息栏：标题左对齐成一列，右列放值，行距放宽
	const ImVec4 colLabel(0.62f, 0.62f, 0.62f, 1.0f);
	ImGui::SetCursorPosX(fIndent);
	ImGui::TextColored(colLabel, "%s", TrPlain("Author"));
	ImGui::SameLine(fIndent + fLabelWidth);
	ImGui::Text("SkyearGuan");

	ImGui::Dummy(ImVec2(0, fSmallGap));
	ImGui::SetCursorPosX(fIndent);
	ImGui::TextColored(colLabel, "%s", TrPlain("License"));
	ImGui::SameLine(fIndent + fLabelWidth);
	ImGui::Text("zlib");

	ImGui::Dummy(ImVec2(0, fSmallGap));
	ImGui::SetCursorPosX(fIndent);
	ImGui::TextColored(colLabel, "%s", TrPlain("Upstream"));
	ImGui::SameLine(fIndent + fLabelWidth);
	ImGui::Text("nipkow (nipkownix)");

	ImGui::Dummy(ImVec2(0, fGap));
	ImGui::SetCursorPosX(fIndent);
	ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + ImGui_PageWidth() - 12 * dpi);
	ImGui_DescWrapped("Released under the zlib license. Original work by nipkow (nipkownix); most of the fixes were researched by emoose and others.");
	ImGui::PopTextWrapPos();

	ImGui::Dummy(ImVec2(0, fSmallGap));
	ImGui::SetCursorPosX(fIndent);
	ImGui::TextDisabled(TrPlain("This build is not affiliated with Capcom."));

	ImGui::Dummy(ImVec2(0, fGap));
	ImGui::Separator();
	ImGui::Dummy(ImVec2(0, fGap));

	// ── 操作按钮：左右留白、按钮之间留 12dp，高度统一 32dp
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(14 * dpi, 8 * dpi));
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(12 * dpi, 10 * dpi));

	ImGui::SetCursorPosX(fIndent);
	if (ImGui::Button(ImGuiI18n_IconLabel(ICON_FA_DOWNLOAD, "Check for updates"), ImVec2(fBtnWidth, fBtnHeight)))
	{
		sLatestReleaseTag.clear();
		if (About_FetchLatestTag(sLatestReleaseTag))
		{
			if (About_IsNewerTag(sLatestReleaseTag))
			{
				eUpdateCheck = UpdateCheckState::Newer;
				bOpenUpdatePopup = true;
			}
			else
				eUpdateCheck = UpdateCheckState::Current;
		}
		else
			eUpdateCheck = UpdateCheckState::Failed;
	}

	ImGui::SetCursorPosX(fIndent);
	if (ImGui::Button(ImGuiI18n_IconLabel(ICON_FA_CODE_BRANCH, "Open GitHub page"), ImVec2(fBtnWidth, fBtnHeight)))
		About_OpenUrl(kAboutRepoUrl);

	ImGui::SameLine(0, 12 * dpi);
	if (ImGui::Button(ImGuiI18n_IconLabel(ICON_FA_COMMENT_ALT_EXCLAMATION, "Report an issue"), ImVec2(fBtnWidth, fBtnHeight)))
		About_OpenUrl(kAboutIssuesUrl);

	ImGui::PopStyleVar(2);

	ImGui::Dummy(ImVec2(0, 10 * dpi));
	ImGui::SetCursorPosX(fIndent);

	switch (eUpdateCheck)
	{
	case UpdateCheckState::Newer:
		ImGui::TextColored(ImVec4(0.95f, 0.76f, 0.28f, 1.0f), TrPlain("A newer version is available: %s"), sLatestReleaseTag.c_str());
		break;
	case UpdateCheckState::Current:
		ImGui::TextColored(ImVec4(0.55f, 0.85f, 0.55f, 1.0f), "%s", TrPlain("This is the latest version."));
		break;
	case UpdateCheckState::Failed:
		ImGui::TextWrapped(TrPlain("Could not connect to GitHub. Check your network and try again."));
		break;
	default:
		ImGui::TextDisabled(TrPlain("Opens the project page: source code, downloads and release notes."));
		break;
	}

	About_RenderUpdatePopup();
}

void cfgMenuRender()
{
	// Min/Max window sizes
	const float min_x = 940.0f * esHook._cur_monitor_dpi;
	const float min_y = 640.0f * esHook._cur_monitor_dpi;

	const float max_x = 1920.0f * esHook._cur_monitor_dpi;
	const float max_y = 1080.0f * esHook._cur_monitor_dpi;

	ImGui::SetNextWindowSizeConstraints(ImVec2(min_x, min_y), ImVec2(max_x, max_y));

	ImGui::Begin("cfgMenu", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoTitleBar);
	{
		auto pos = ImGui::GetWindowPos();
		auto draw = ImGui::GetWindowDrawList();

		float leftside_size_x = 200; // Base
		leftside_size_x *= esHook._cur_monitor_dpi;

		float topright_size_y = 71; // Base
		topright_size_y *= 1.0f;
		topright_size_y *= esHook._cur_monitor_dpi;

		// Left side BG
		draw->AddRectFilled(ImVec2(pos.x + 0, pos.y + 0), ImVec2(pos.x + leftside_size_x + 1, pos.y + ImGui::GetWindowHeight()), ImGui::GetColorU32(ImGuiCol_WindowBg), 10.f, 5);

		// Right side BG
		draw->AddRectFilled(ImVec2(pos.x + leftside_size_x, pos.y + 0), ImVec2(pos.x + ImGui::GetWindowWidth(), pos.y + ImGui::GetWindowHeight()), ImGui::GetColorU32(ImGuiCol_ChildBg), 8.f, 10);

		// Top right separator
		draw->AddLine(ImVec2(pos.x + leftside_size_x + 10, round(pos.y + topright_size_y)), ImVec2(pos.x + ImGui::GetItemRectSize().x - 15, round(pos.y + topright_size_y)), ImColor(150, 10, 40));

		// Setup tab buttons
		{
			ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
			ImGui::BeginChild("left side", ImVec2(leftside_size_x, 0));
			ImGui::PopStyleColor();

			ImColor icn_color = ImColor(230, 15, 95);

			ImColor active = ImColor(150, 10, 40, 255);
			ImColor inactive = ImColor(31, 30, 31, 0);

			ImVec2 btn_size = ImVec2(leftside_size_x - 28, 31 * 1.0f * esHook._cur_monitor_dpi);

			// cfgMenu 标题：放大 + 伪粗（同一串描两遍），版本号放到下一行浅色小字
			ImGui::SetCursorPos(ImVec2(12 * esHook._cur_monitor_dpi, 8 * esHook._cur_monitor_dpi));
			{
				const char* szTitle = "RE4 Tweaks Reloaded";
				const float fMenuFontSize = ImGui::GetFontSize();
				const float fTitleSize = fMenuFontSize * 1.28f;

				ImVec2 posTitle = ImGui::GetCursorScreenPos();
				ImVec2 szTitleText = ImGui::GetFont()->CalcTextSizeA(fTitleSize, FLT_MAX, 0.0f, szTitle);
				ImU32 colTitle = ImGui::GetColorU32(ImGuiCol_Text);

				draw->AddText(ImGui::GetFont(), fTitleSize, posTitle, colTitle, szTitle);
				draw->AddText(ImGui::GetFont(), fTitleSize, ImVec2(posTitle.x + 0.7f, posTitle.y), colTitle, szTitle);

				ImGui::Dummy(ImVec2(szTitleText.x, szTitleText.y));

				char aVersion[64] = {};
				snprintf(aVersion, sizeof(aVersion), TrPlain("Version %s"), APP_VERSION);
				ImGui::SetCursorPosX(12 * esHook._cur_monitor_dpi);
				ImGui::TextDisabled(aVersion);
			}

			// 界面语言切换（English / 简体中文 / 繁體中文 / 日本語 / 한국어 / Español / Français / Deutsch）
			ImGui::Dummy(ImVec2(0, 4 * esHook._cur_monitor_dpi));
			ImGui::SetCursorPosX(12 * esHook._cur_monitor_dpi);
			ImGui::Text(TrPlain("Language"));
			ImGui::SameLine(0, 10 * esHook._cur_monitor_dpi);
			// 这里在左侧栏里，要按左侧栏自己的可用宽度算，不能用页面的统一宽度
			float fLangComboWidth = ImGui::GetContentRegionAvail().x - 12 * esHook._cur_monitor_dpi;
			if (fLangComboWidth < 96 * esHook._cur_monitor_dpi)
				fLangComboWidth = 96 * esHook._cur_monitor_dpi;

			// 下拉框里的文字内边距走全局 FramePadding，
			// 不再单独加宽（之前左边加了 8dp、右边没加，看着偏）
			bool bLangChanged = false;
			{
				bLangChanged = ImGuiI18n_DrawLanguageCombo(fLangComboWidth);
			}

			if (bLangChanged)
			{
				re4t::cfg->SaveMenuLanguage();

				// 调试窗口标题里含语言相关文字，切换后需按新语言重建
				for (auto& window : DebugWindows)
					window->UpdateWindowTitle();
			}

			ImGui::Dummy(ImVec2(30, 8 * esHook._cur_monitor_dpi));

			// Display
			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			ImGui_TabButton("##display", TrPlain("Display"), active, inactive, MenuTab::Display, ICON_FA_DESKTOP, icn_color, IM_COL32_WHITE, btn_size);
			ImGui::Spacing();

			// Audio
			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			ImGui_TabButton("##audio", TrPlain("Audio"), active, inactive, MenuTab::Audio, ICON_FA_HEADPHONES, icn_color, IM_COL32_WHITE, btn_size);
			ImGui::Spacing();

			// Mouse
			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			ImGui_TabButton("##mouse", TrPlain("Mouse"), active, inactive, MenuTab::Mouse, ICON_FA_LOCATION_ARROW, icn_color, IM_COL32_WHITE, btn_size);
			ImGui::Spacing();

			// Keyboard
			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			ImGui_TabButton("##keyboard", TrPlain("Keyboard"), active, inactive, MenuTab::Keyboard, ICON_FA_KEYBOARD, icn_color, IM_COL32_WHITE, btn_size);
			ImGui::Spacing();

			// Controller
			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			ImGui_TabButton("##controller", TrPlain("Controller"), active, inactive, MenuTab::Controller, ICON_FA_JOYSTICK, icn_color, IM_COL32_WHITE, btn_size);
			ImGui::Spacing();

			// Frame rate
			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			ImGui_TabButton("##framerate", TrPlain("Frame rate"), active, inactive, MenuTab::Framerate, ICON_FA_CHESS_CLOCK, icn_color, IM_COL32_WHITE, btn_size);
			ImGui::Spacing();

			// Gameplay
			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			ImGui_TabButton("##gameplay", TrPlain("Gameplay"), active, inactive, MenuTab::Gameplay, ICON_FA_BIOHAZARD, icn_color, IM_COL32_WHITE, btn_size);
			ImGui::Spacing();
			
			// Misc
			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			ImGui_TabButton("##misc", TrPlain("Misc"), active, inactive, MenuTab::Misc, ICON_FA_COG, icn_color, IM_COL32_WHITE, btn_size);
			ImGui::Spacing();

			// Memory
			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			ImGui_TabButton("##memory", TrPlain("Memory"), active, inactive, MenuTab::Memory, ICON_FA_CALCULATOR, icn_color, IM_COL32_WHITE, btn_size);
			ImGui::Spacing();

			// Hotkeys
			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			ImGui_TabButton("##hotkeys", TrPlain("Hotkeys"), active, inactive, MenuTab::Hotkeys, ICON_FA_LAMBDA, icn_color, IM_COL32_WHITE, btn_size);
			ImGui::Spacing();

			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			if (!re4t::cfg->bTrainerEnable)
			{
				if (ImGui_TabButton("##trainer", TrPlain("Trainer"), active, inactive, MenuTab::Trainer, ICON_FA_SHOE_PRINTS, ImColor(255, 255, 255, 60), ImColor(255, 255, 255, 60), btn_size))
					ImGui::OpenPopup(Tr("Trainer menu"));

				// Always center this window when appearing
				ImVec2 center = ImGui::GetMainViewport()->GetCenter();
				ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

				if (ImGui::BeginPopupModal(Tr("Trainer menu"), NULL, ImGuiWindowFlags_AlwaysAutoResize))
				{
					ImGui::Text(TrPlain("Warning: this section contains cheats & patches that may ruin your game experience,\nor break things in the game.\n\nAre you sure you want to use the trainer menu?\n\n"));
					ImGui::Separator();

					ImGui::SetCursorPos(ImVec2(ImGui::GetWindowWidth() - 265, ImGui::GetCursorPos().y));

					if (ImGui::Button(Tr("Yes"), ImVec2(120, 0)))
					{
						re4t::cfg->bTrainerEnable = true;
						re4t::cfg->WriteSettings(true);
						ImGui::CloseCurrentPopup();
					}

					ImGui::SetItemDefaultFocus();
					ImGui::SameLine();

					if (ImGui::Button(Tr("Cancel"), ImVec2(120, 0)))
					{
						Tab = MenuTab::Display;
						ImGui::CloseCurrentPopup();
					}

					ImGui::EndPopup();
				}

			}
			else
				ImGui_TabButton("##trainer", TrPlain("Trainer"), active, inactive, MenuTab::Trainer, ICON_FA_SHOE_PRINTS, icn_color, IM_COL32_WHITE, btn_size);

			// About（关于）
			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			ImGui_TabButton("##about", TrPlain("About"), active, inactive, MenuTab::About, ICON_FA_INFO_CIRCLE, icn_color, IM_COL32_WHITE, btn_size);
			ImGui::Spacing();

			ImGui::Dummy(ImVec2(0.0f, 12.0f * esHook._cur_monitor_dpi));

			// Save/Load
			float sl_btn_size_x = (leftside_size_x / 2) - 18;
			float sl_btn_size_y = 38.0f;
			sl_btn_size_y *= esHook._cur_monitor_dpi;

			// 左侧栏里把保存 / 放弃按钮推到面板底部，按左侧栏自己的可用宽高算
			ImGui::Dummy(ImVec2(ImGui::GetContentRegionAvail().x - 10 - sl_btn_size_x, ImGui::GetContentRegionAvail().y - 10 - sl_btn_size_y));

			// Separator
			draw->AddLine(ImVec2(ImGui::GetCursorScreenPos().x + 10, ImGui::GetCursorScreenPos().y - 10), ImVec2(ImGui::GetCursorScreenPos().x + leftside_size_x - 20, ImGui::GetCursorScreenPos().y - 10), ImColor(150, 10, 40));

			ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.51f, 0.00f, 0.14f, 0.00f));
			// 这两颗按钮宽度固定、标签又长（德语「Änderungen verwerfen」），
			// 内边距用全局 7dp 会挤掉 6dp 文字空间，这里保持原来窄一点的 4dp
			ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(4.0f, ImGui::GetStyle().FramePadding.y));
			ImGui::Dummy(ImVec2(0, 13 * esHook._cur_monitor_dpi)); ImGui::SameLine();
			if (ImGui::Button(ImGuiI18n_IconLabel(ICON_FA_ERASER, "Discard"), ImVec2(sl_btn_size_x, sl_btn_size_y)))
			{
				re4t::cfg->ReadSettings();
				bRebuildFont = true;   // 放弃更改后语言可能变回去，字体要跟着重建
			}

			ImGui::SameLine();

			if (ImGui::Button(ImGuiI18n_IconLabel(ICON_FA_CODE, "Save"), ImVec2(sl_btn_size_x, sl_btn_size_y)))
			{
				// Parse key combos on save
				re4t::cfg->ParseHotkeys();

				// Update console title
				con.TitleKeyCombo = re4t::cfg->sConsoleKeyCombo;

				re4t::cfg->WriteSettings(false);
			}
			ImGui::PopStyleVar();

			ImGui::PopStyleColor();

			ImGui::EndChild();
		}

		ImGui::SameLine();

		// Setup top right
		{
			ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
			ImGui::BeginChild("top right", ImVec2(0, topright_size_y), false, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
			ImGui::PopStyleColor();

			// ── 顶栏：第一行「暂停游戏」，第二行搜索框。搜索框单独占一行后
			// 不用再和复选框抢宽度，清空按钮也就不会被右边缘裁掉。
			const float fDpiTop = esHook._cur_monitor_dpi;
			const ImGuiStyle& styleTop = ImGui::GetStyle();
			const float fGap = styleTop.ItemSpacing.x;
			const float fRowH = ImGui::GetFrameHeight();

			// 原来复选框贴着面板上边缘，往下让 6dp
			const float fRowTopY = styleTop.WindowPadding.y + 6.0f * fDpiTop;
			ImGui::SetCursorPos(ImVec2(styleTop.WindowPadding.x, fRowTopY));

			if (ImGui::Checkbox(Tr("Pause game"), &bPauseGameWhileInCfgMenu))
			{
				PauseGame(bCfgMenuOpen && bPauseGameWhileInCfgMenu);
			}
			if (ImGui::IsItemHovered())
				ImGui::SetTooltip(TrPlain("Keep the game frozen while the config menu is open"));

			// ── 第二行：搜索框 + 清空按钮，从左内边距开始，宽度按这一行剩下的空间算
			const float fRow2Y = fRowTopY + fRowH + 8.0f * fDpiTop;

			ImGui::SetCursorPos(ImVec2(styleTop.WindowPadding.x, fRow2Y));

			const float fClearW = fRowH;
			float fSearchW = 320.0f * fDpiTop;
			const float fRowAvail = ImGui::GetContentRegionAvail().x - fGap - fClearW;

			if (fSearchW > fRowAvail)
				fSearchW = fRowAvail;
			if (fSearchW < 100.0f * fDpiTop)
				fSearchW = 100.0f * fDpiTop;

			ImGui::PushID("#optionsfilter");
			const std::string searchLabel = TrPlain("Search");
			OptionsFilter.Draw2(searchLabel.c_str(), fSearchW);
			ImGui::PopID();

			ImGui::SameLine(0.0f, fGap);
			ImGui::SetCursorPosY(fRow2Y);
			if (ImGui_SearchClearButton(fClearW, fRowH))
				OptionsFilter.Clear();

			// ── 第三行：未保存 / 需要重启的提示
			if (re4t::cfg->HasUnsavedChanges || NeedsToRestart)
			{
				ImGui::SetCursorPos(ImVec2(styleTop.WindowPadding.x, fRow2Y + fRowH + 5.0f * fDpiTop));

				bool bHasPrevTip = false;

				if (re4t::cfg->HasUnsavedChanges)
				{
					ImGui::BulletText("%s", TrPlain("You have unsaved changes!"));
					bHasPrevTip = true;
				}

				if (NeedsToRestart)
				{
					if (bHasPrevTip)
						ImGui::SameLine(0, 32.0f * fDpiTop);

					ImGui::BulletText("%s", TrPlain("Changes that have been made require the game to be restarted!"));
				}
			}

			ImGui::EndChild();
		}

		// Setup item view
		{
			ImGui::SetCursorPos(ImVec2(leftside_size_x + 16, topright_size_y + 10));

			ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
			ImGui::BeginChild("right side", ImVec2(0, 0));
			ImGui::PopStyleColor();

			// 各标签页统一按「永远给滚动条留一条位置」来排版：
			// 一页放得下的标签（音频）和要滚动的标签（显示）左右边界完全一致，
			// 切页时内容不会因为滚动条出现/消失而左右跳一下。
			ImGui_SyncPageContentWidth();

			ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(16.f, 16.f));

			int columnCount = 1 + (int)((ImGui::GetWindowWidth() / (716.0f * esHook._cur_monitor_dpi)) * 1.5f);

			// 页面标题：当前标签名放大加粗，与下面的选项名、说明形成层次
			if (Tab != MenuTab::Trainer && Tab != MenuTab::About)
			{
				const char* szHeading = nullptr;
				switch (Tab)
				{
				case MenuTab::Display:    szHeading = "Display";    break;
				case MenuTab::Audio:      szHeading = "Audio";      break;
				case MenuTab::Mouse:      szHeading = "Mouse";      break;
				case MenuTab::Keyboard:   szHeading = "Keyboard";   break;
				case MenuTab::Controller: szHeading = "Controller"; break;
				case MenuTab::Framerate:  szHeading = "Frame rate"; break;
				case MenuTab::Gameplay:   szHeading = "Gameplay";   break;
				case MenuTab::Misc:       szHeading = "Misc";       break;
				case MenuTab::Memory:     szHeading = "Memory";     break;
				case MenuTab::Hotkeys:    szHeading = "Hotkeys";    break;
				default: break;
				}

				if (szHeading != nullptr)
				{
					const char* szHeadingText = TrPlain(szHeading);
					const float fHeadingSize = ImGui::GetFontSize() * 1.15f;

					ImDrawList* drawHeading = ImGui::GetWindowDrawList();
					ImVec2 posHeading = ImGui::GetCursorScreenPos();
					ImU32 colHeading = ImGui::GetColorU32(ImGuiCol_Text);

					drawHeading->AddText(ImGui::GetFont(), fHeadingSize, posHeading, colHeading, szHeadingText);
					drawHeading->AddText(ImGui::GetFont(), fHeadingSize, ImVec2(posHeading.x + 0.6f, posHeading.y), colHeading, szHeadingText);

					ImVec2 szHeadingSize = ImGui::GetFont()->CalcTextSizeA(fHeadingSize, FLT_MAX, 0.0f, szHeadingText);
					ImGui::Dummy(ImVec2(szHeadingSize.x, szHeadingSize.y + 6 * esHook._cur_monitor_dpi));

					ImVec2 posLine = ImGui::GetCursorScreenPos();
					drawHeading->AddLine(posLine, ImVec2(posLine.x + ImGui_PageWidth() - 8 * esHook._cur_monitor_dpi, posLine.y),
						ImColor(150, 10, 40), 1.0f);
					ImGui::Dummy(ImVec2(0, 10 * esHook._cur_monitor_dpi));
				}
			}

			if (Tab == MenuTab::Display)
			{
				if (ImGui::BeginTable(Tr("Display"), columnCount, ImGuiTableFlags_PadOuterX, ImVec2(ImGui_PageWidth(), 0)))
				{
					ImGui_ColumnInit();

					// Vulkan
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "Vulkan") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("UseVulkanRenderer"), &re4t::dxvk::cfg->bUseVulkanRenderer))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}
						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Enables the use of the DXVK-based vulkan renderer, which provides better performance on newer hardware.");
						ImGui_DescWrapped("(Not recommended on older GPUs)");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::BeginDisabled(!re4t::dxvk::cfg->bUseVulkanRenderer);

						if (ImGui::Checkbox(Tr("ShowFPS"), &re4t::dxvk::cfg->bShowFPS))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_DescWrapped("Shows a frame rate counter on the top left of the screen.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						if (ImGui::Checkbox(Tr("ShowGPULoad"), &re4t::dxvk::cfg->bShowGPULoad))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_DescWrapped("Shows a estimated GPU load. May be inaccurate.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						if (ImGui::Checkbox(Tr("ShowDeviceInfo"), &re4t::dxvk::cfg->bShowDeviceInfo))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_DescWrapped("Shows the name of the GPU and the driver version.");

						ImGui::EndDisabled();
					}

					// FOVAdditional
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FOV") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("FOVAdditional"), &re4t::cfg->bEnableFOV))
						{
							re4t::cfg->HasUnsavedChanges = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui_DescWrapped("Additional FOV value.");
						ImGui_DescWrapped("20 seems good for most cases.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::PushItemWidth(ImGui_PageWidthAvail() - ImGui::CalcTextSize(TrPlain("FOV Slider")).x);
						ImGui::BeginDisabled(!re4t::cfg->bEnableFOV);
						ImGui::SliderFloat(Tr("FOV Slider"), &re4t::cfg->fFOVAdditional, 0.0f, 50.0f, "%.0f", ImGuiSliderFlags_AlwaysClamp);
						ImGui::EndDisabled();
						ImGui::PopItemWidth();

						if (!re4t::cfg->bEnableFOV)
							re4t::cfg->fFOVAdditional = 0.0f;
					}

					// DisableVsync
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "DisableVsync") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("DisableVsync"), &re4t::cfg->bDisableVsync))
						{
							re4t::cfg->HasUnsavedChanges = true;

							// Trigger resolution change to make apply the new v-sync option
							bio4::D3D_SetupResolution(*bio4::g_D3D::Width_1, *bio4::g_D3D::Height_1);
							bio4::ScreenReSize(0x200, 0x1C0);
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Force V-Sync to be disabled. For some reason the vanilla game doesn't provide a functional way to do this.");
					}

					// Aspect ratio tweaks
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "Aspect ratio UltraWideAspectSupport SideAlignHUD Stretch Black Bars") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						ImGui::Spacing();
						ImGui_DescWrapped("Aspect ratio tweaks");

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("UltraWideAspectSupport"), &re4t::cfg->bUltraWideAspectSupport);
						ImGui_DescWrapped("Fixes the incorrect aspect ratio when playing in ultrawide resolutions, preventing the image from being cut off and the HUD appearing off-screen.");
						ImGui_DescWrapped("(Change the resolution for this setting to take effect)");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::BeginDisabled(!re4t::cfg->bUltraWideAspectSupport);
						if (ImGui::Checkbox(Tr("SideAlignHUD"), &re4t::cfg->bSideAlignHUD))
						{
							re4t::cfg->HasUnsavedChanges = true;
							re4t::HUDTweaks::ResetLifeMeter();
						}

						ImGui_DescWrapped("Moves the HUD to the right side of the screen.");

						ImGui::Spacing();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("StretchFullscreenImages"), &re4t::cfg->bStretchFullscreenImages);
						ImGui_DescWrapped("Streches some images to fit the screen, such as the images shown when reading \"Files\".");

						ImGui::Spacing();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("StretchVideos"), &re4t::cfg->bStretchVideos);
						ImGui_DescWrapped("Streches pre-rendered videos to fit the screen.");
						ImGui::EndDisabled();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_ItemSeparator2();
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("Remove16by10BlackBars"), &re4t::cfg->bRemove16by10BlackBars);
						ImGui_DescWrapped("Removes top and bottom black bars that are present when playing in 16:10. Will crop a few pixels from each side of the screen.");
						ImGui_DescWrapped("(Change the resolution for this setting to take effect)");
					}

					// FixDPIScale
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixDPIScale") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("FixDPIScale"), &re4t::cfg->bFixDPIScale))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Forces game to run at normal 100%% DPI scaling, fixes resolution issues for players that have above 100%% DPI scaling set.");
					}

					// FixDisplayMode
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "Display Mode") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("FixDisplayMode"), &re4t::cfg->bFixDisplayMode))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Allows game to use non - 60Hz refresh rates in fullscreen, fixing the black screen issue people have when starting the game.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::BeginDisabled(!re4t::cfg->bFixDisplayMode);
						if (ImGui::Checkbox(Tr("OnlyShowHighestRefreshRates"), &re4t::cfg->bOnlyShowHighestRefreshRates))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}
						ImGui_DescWrapped("When using FixDisplayMode, only display the highest refresh rate available for each resolution in the game's config menu.");
						ImGui::EndDisabled();
					}

					// OverrideLaserColor
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "OverrideLaserColor RainbowLaser") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("OverrideLaserColor"), &re4t::cfg->bOverrideLaserColor);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Overrides the color of the laser sights.");
						ImGui_DescWrapped("Note: The game's vanilla config.ini contains a setting to change the alpha/opacity of the laser, but since it doesn't work, we don't include it here.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui::BeginDisabled(!re4t::cfg->bOverrideLaserColor || re4t::cfg->bRainbowLaser);
						ImGui::ColorEdit4(Tr("Laser color picker"), fLaserColorPicker, ImGuiColorEditFlags_PickerHueWheel | ImGuiColorEditFlags_NoAlpha | ImGuiColorEditFlags_NoInputs);
						if (ImGui::IsItemEdited())
						{
							re4t::cfg->iLaserR = (int)(fLaserColorPicker[0] * 255.0f);
							re4t::cfg->iLaserG = (int)(fLaserColorPicker[1] * 255.0f);
							re4t::cfg->iLaserB = (int)(fLaserColorPicker[2] * 255.0f);
						}
						ImGui::EndDisabled();

						ImGui::Spacing();

						ImGui::BeginDisabled(!re4t::cfg->bOverrideLaserColor);
						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("RainbowLaser"), &re4t::cfg->bRainbowLaser);
						ImGui::EndDisabled();

						if (!re4t::cfg->bOverrideLaserColor)
							re4t::cfg->bRainbowLaser = false;
					}

					// RestorePickupTransparency
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "RestorePickupTransparency") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("RestorePickupTransparency"), &re4t::cfg->bRestorePickupTransparency);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Restores transparency on the item pickup screeen.");
					}

					// DisableBrokenFilter03
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "DisableBrokenFilter03") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("DisableBrokenFilter03"), &re4t::cfg->bDisableBrokenFilter03);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("This filter was originally meant to add an extra glow effect on certain fire sources, but it was broken when the game was ported to the Xbox 360, making the entire image have an orange tint overlay applied to it.");
						ImGui_DescWrapped("(if you're using the HD Project, you should disable this option)");
					}

					// FixBlurryImage
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixBlurryImage") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("FixBlurryImage"), &re4t::cfg->bFixBlurryImage);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Fixes a problem related to a vertex buffer that caused the image to be slightly blurred, making the image much sharper and clearer.");
					}

					// DisableFilmGrain
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "DisableFilmGrain") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("DisableFilmGrain"), &re4t::cfg->bDisableFilmGrain);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Disables the film grain overlay that is present in most sections of the game.");
					}

					// FixWaterScaling
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixWaterScaling") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("ImproveWater"), &re4t::cfg->bImproveWater);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10));
						ImGui_DescWrapped("Improves some of the water effects, fixing the \"jelly-like\" water that is present in some areas.");
						ImGui_DescWrapped("(if you're using the HD Project, you should disable this option)");
					}

					// EnableGCBlur
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "EnableGCBlur") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("EnableGCBlur"), &re4t::cfg->bEnableGCBlur))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Restores DoF blurring from the GC version, which was removed/unimplemented in later ports.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						if (ImGui::RadioButton(Tr("Enhanced"), &iGCBlurMode, 0))
							re4t::cfg->bUseEnhancedGCBlur = true;
						ImGui::Indent(29.0);
						ImGui_DescWrapped("Slightly improved implementation to look better on modern high-definition displays.");
						ImGui::Unindent(29.0);

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						if (ImGui::RadioButton(Tr("Classic"), &iGCBlurMode, 1))
							re4t::cfg->bUseEnhancedGCBlur = false;
						ImGui::Indent(29.0);
						ImGui_DescWrapped("The original GC implementation.");
						ImGui::Unindent(29.0);

					}

					// EnableGCScopeBlur
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "EnableGCScopeBlur") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("EnableGCScopeBlur"), &re4t::cfg->bEnableGCScopeBlur))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Restores outer-scope blurring when using a scope, which was removed/unimplemented in later ports.");
					}

					// WindowBorderless
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "WindowBorderless") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("WindowBorderless"), &re4t::cfg->bWindowBorderless))
						{
							re4t::cfg->HasUnsavedChanges = true;

							// Trigger resolution change to apply changes
							if (!*bio4::g_D3D::Fullscreen)
							{
								bio4::D3D_SetupResolution(*bio4::g_D3D::Width_1, *bio4::g_D3D::Height_1);
								bio4::ScreenReSize(0x200, 0x1C0);
							}
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Whether to use a borderless-window when using windowed-mode.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_ItemSeparator2();
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						if (ImGui::Checkbox(Tr("EnableWindowResize"), &re4t::cfg->bEnableWindowResize))
						{
							re4t::cfg->HasUnsavedChanges = true;

							// Trigger resolution change to apply changes
							if (!*bio4::g_D3D::Fullscreen)
							{
								bio4::D3D_SetupResolution(*bio4::g_D3D::Width_1, *bio4::g_D3D::Height_1);
								bio4::ScreenReSize(0x200, 0x1C0);
							}
						}

						ImGui_DescWrapped("When playing in windowed mode, allow the game window to be resized by dragging the window borders.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_ItemSeparator2();
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui_DescWrapped("Position to draw the game window when using windowed mode.");
						ImGui_DescWrapped("-1 will use the games default (usually places it at 0,0)");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui::BeginDisabled(re4t::cfg->bRememberWindowPos);
						ImGui::PushItemWidth(150 * 1.0f * esHook._cur_monitor_dpi);
						ImGui::InputInt(Tr("X Pos"), &re4t::cfg->iWindowPositionX);
						ImGui::InputInt(Tr("Y Pos"), &re4t::cfg->iWindowPositionY);
						ImGui::PopItemWidth();
						ImGui::EndDisabled();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						if (ImGui::Checkbox(Tr("RememberWindowPos"), &re4t::cfg->bRememberWindowPos))
						{
							re4t::cfg->HasUnsavedChanges = true;

							if (re4t::cfg->bRememberWindowPos)
							{
								RECT rect;
								GetWindowRect(hWindow, &rect);

								re4t::cfg->iWindowPositionX = rect.left;
								re4t::cfg->iWindowPositionY = rect.top;
							}
						}
						ImGui_DescWrapped("Remember the last window position. This automatically updates the \"X Pos\" and \"Y Pos\" values above.");
					}

					if ((ImGuiI18n_FilterMatch(OptionsFilter, "RepositionHUD Offset") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						// Reposition HUD
						if (ImGui::Checkbox(Tr("RepositionHUD"), &re4t::cfg->bRepositionHUD))
						{
							re4t::cfg->HasUnsavedChanges = true;
							if (re4t::cfg->bRepositionHUD)
								re4t::HUDTweaks::UpdateHUDOffsets();
							else if (re4t::cfg->fHUDOffsetX || re4t::cfg->fHUDOffsetY)
								re4t::HUDTweaks::ResetLifeMeter();
						}
						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Move the life meter HUD relative to its default position.");
						ImGui_DescWrapped("(Hold Ctrl to make larger adjustments)");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui::BeginDisabled(!re4t::cfg->bRepositionHUD);
						ImGui::PushItemWidth(150 * 1.0f * esHook._cur_monitor_dpi);
						if (ImGui::InputFloat(Tr("X Offset"), &re4t::cfg->fHUDOffsetX, 0.1f, 1.0f))
						{
							re4t::cfg->HasUnsavedChanges = true;
							re4t::HUDTweaks::UpdateHUDOffsets();
						}
						if (ImGui::InputFloat(Tr("Y Offset"), &re4t::cfg->fHUDOffsetY, 0.1f, 1.0f))
						{
							re4t::cfg->HasUnsavedChanges = true;
							re4t::HUDTweaks::UpdateHUDOffsets();
						}
						ImGui::PopItemWidth();
						ImGui::EndDisabled();
					}

					if ((ImGuiI18n_FilterMatch(OptionsFilter, "SmallerHUD SmallerActionPrompts") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						//SmallerHUD 
						if (ImGui::Checkbox(Tr("SmallerHUD"), &re4t::cfg->bSmallerHUD))
						{
							re4t::cfg->HasUnsavedChanges = true;
							re4t::HUDTweaks::ResetLifeMeter();
						}
						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Makes the life meter HUD smaller.");

						// SmallerActionPrompts
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("SmallerActionPrompts"), &re4t::cfg->bSmallerActionPrompts);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Makes interact button and QTE prompts smaller.");
					}

					// HideZoomControlHints 
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "HideZoomControlHints Rifle Scope Binoculars") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("HideZoomControlHints"), &re4t::cfg->bHideZoomControlHints);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Hides zoom control reminders from the weapon scope and binocular HUDs.");
					}

					ImGui_ColumnFinish();
					ImGui::EndTable();
				}
			}
			
			if (Tab == MenuTab::Audio)
			{
				if (ImGui::BeginTable(Tr("Audio"), 2, ImGuiTableFlags_PadOuterX, ImVec2(ImGui_PageWidth(), 0)))
				{
					ImGui_ColumnInit();

					// Audio volume
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "Audio volume") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						ImGui::Spacing();
						ImGui_DescWrapped("Adjust the volume of the game");

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui_DescWrapped("Cutscene Volume will also affect volume of merchant screen dialogue, as that seems to be handled the same way as cutscenes.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::PushItemWidth(ImGui_PageWidthAvail() - ImGui::CalcTextSize(TrPlain("Cutscene Volume")).x);
						bool changed = ImGui::SliderInt(Tr("Master Volume"), &re4t::cfg->iVolumeMaster, 0, 100, "%d", ImGuiSliderFlags_AlwaysClamp);
						changed |= ImGui::SliderInt(Tr("Music Volume"), &re4t::cfg->iVolumeBGM, 0, 100, "%d", ImGuiSliderFlags_AlwaysClamp);
						changed |= ImGui::SliderInt(Tr("Effect Volume"), &re4t::cfg->iVolumeSE, 0, 100, "%d", ImGuiSliderFlags_AlwaysClamp);
						changed |= ImGui::SliderInt(Tr("Cutscene Volume"), &re4t::cfg->iVolumeCutscene, 0, 100, "%d", ImGuiSliderFlags_AlwaysClamp);
						ImGui::PopItemWidth();

						if (changed)
						{
							re4t::cfg->HasUnsavedChanges = true;
							re4t::AudioTweaks::UpdateVolume();
						}
					}

					// GC sound effects
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "RestoreGCSoundEffects") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("RestoreGCSoundEffects"), &re4t::cfg->bRestoreGCSoundEffects);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Restores certain sound effects that were changed from the original GC release.");
						ImGui_DescWrapped("(currently only changes sound of the knife)");
					}

					// SilenceArmoredAshley
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "SilenceArmoredAshley") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("SilenceArmoredAshley"), &re4t::cfg->bSilenceArmoredAshley);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Silence Ashley's armored outfit (\"Special 2\").");
						ImGui_DescWrapped("For those who also hate the constant \"Clank Clank Clank\".");
					}

					ImGui_ColumnFinish();
					ImGui::EndTable();
				}
			}
						
			if (Tab == MenuTab::Mouse)
			{
				if (ImGui::BeginTable(Tr("Mouse"), columnCount, ImGuiTableFlags_PadOuterX, ImVec2(ImGui_PageWidth(), 0)))
				{
					ImGui_ColumnInit();

					// CameraImprovements
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "CameraImprovements") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("CameraImprovements"), &re4t::cfg->bCameraImprovements);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Provides a small set of camera tweaks:");

						ImGui_DescBulletText("Aim weapons in the direction the camera is pointing to");
						ImGui_DescBulletText("Stop camera from being randomly reset");
						ImGui_DescBulletText("Allow full 360 degree movement");
						ImGui_DescBulletText("Smoother and more responsive movement");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::BeginDisabled(!re4t::cfg->bCameraImprovements);
						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("ResetCameraAfterUsingWeapons"), &re4t::cfg->bResetCameraAfterUsingWeapons);
						ImGui_DescWrapped("Center the camera after using weapons.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("ResetCameraAfterUsingKnife"), &re4t::cfg->bResetCameraAfterUsingKnife);
						ImGui_DescWrapped("Center the camera after using the knife.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("ResetCameraWhenRunning"), &re4t::cfg->bResetCameraWhenRunning);
						ImGui_DescWrapped("Center the camera when the run key is pressed.");
						ImGui_DescWrapped("Only used if MouseTurning isn't enabled.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::PushItemWidth(ImGui_PageWidthAvail() - ImGui::CalcTextSize(TrPlain("Camera sensitivity")).x);
						ImGui::SliderFloat(Tr("Camera sensitivity"), &re4t::cfg->fCameraSensitivity, 0.50f, 2.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
						ImGui::EndDisabled();
						ImGui::PopItemWidth();
					}

					// UseMouseTurning
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "UseMouseTurning") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("UseMouseTurning"), &re4t::cfg->bUseMouseTurning);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Provides alternative ways to turn the character using the mouse.");
						ImGui_DescWrapped("\"Modern\" aiming mode in the game's settings is recommended.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::RadioButton(Tr("Type A"), &re4t::cfg->iMouseTurnType, MouseTurnTypes::TypeA);
						ImGui::Indent(29.0);
						ImGui_DescWrapped("The character's rotation is influenced by the camera's position, similar to Resident Evil 6.");
						ImGui_DescWrapped("Using CameraImprovements is recommended.");
						ImGui::Unindent(29.0);

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::RadioButton(Tr("Type B"), &re4t::cfg->iMouseTurnType, MouseTurnTypes::TypeB);
						ImGui::Indent(29.0);
						ImGui_DescWrapped("The character's rotation is directly changed by the mouse, similar to Resident Evil 5.");
						ImGui::Unindent(29.0);

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::PushItemWidth(ImGui_PageWidthAvail() - ImGui::CalcTextSize(TrPlain("Type B sensitivity")).x - 60);
						ImGui::BeginDisabled(!(re4t::cfg->bUseMouseTurning && (re4t::cfg->iMouseTurnType == MouseTurnTypes::TypeB)));
						ImGui::Indent(29.0);
						ImGui::SliderFloat(Tr("Type B sensitivity"), &re4t::cfg->fTurnTypeBSensitivity, 0.50f, 2.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
						ImGui::EndDisabled();
						ImGui::PopItemWidth();
						ImGui::Unindent(29.0);
					}

					// UseRawMouseInput
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "UseRawMouseInput") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("UseRawMouseInput"), &re4t::cfg->bUseRawMouseInput);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Makes the game use Raw Input for aiming and turning (if MouseTurning is enabled).");
						ImGui_DescWrapped("Greatly improves mouse input by removing negative/positive accelerations that were being applied both by the game and by Direct Input.");
						ImGui_DescWrapped("This option automatically enables the game's \"Modern\" aiming mode, and is incompatible with the \"Classic\" mode.");
					}

					// DetachCameraFromAim
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "DetachCameraFromAim") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("DetachCameraFromAim"), &re4t::cfg->bDetachCameraFromAim);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("When using the \"Modern\" mouse setting, the game locks the camera position to the aiming position, making both move together.");
						ImGui_DescWrapped("Although this is the expected behavior in most games, some people might prefer to keep the original camera behavior while also having the benefits from \"Modern\" aiming.");
						ImGui_DescWrapped("Enabling this will also restore the horizontal aiming sway that was lost when the devs implemented \"Modern\" aiming.");
					}

					// FixSniperZoom
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixSniperZoom") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("FixSniperZoom"), &re4t::cfg->bFixSniperZoom);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Prevents the camera from being randomly displaced after you zoom with a sniper rifle when using keyboard and mouse.");
					}

					// FixSniperFocus
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixSniperFocus") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("FixSniperFocus"), &re4t::cfg->bFixSniperFocus))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("When zooming in and out with the sniper rifle, this option makes the \"focus\" animation look similar to how it looks like with a controller.");
						ImGui_DescWrapped("Requires EnableGCBlur to be enabled.");
					}

					// FixRetryLoadMouseSelector
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixRetryLoadMouseSelector") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("FixRetryLoadMouseSelector"), &re4t::cfg->bFixRetryLoadMouseSelector);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Prevents the game from overriding your selection in the \"Retry / Load\" screen when moving the mouse before confirming an action.");
						ImGui_DescWrapped("This bug usually causes people to return to the main menu by mistake, when they actually wanted to just restart from the last checkpoint.");
					}

					ImGui_ColumnFinish();
					ImGui::EndTable();
				}
			}

			if (Tab == MenuTab::Keyboard)
			{
				if (ImGui::BeginTable(Tr("Keyboard"), columnCount, ImGuiTableFlags_PadOuterX, ImVec2(ImGui_PageWidth(), 0)))
				{
					ImGui_ColumnInit();

					// FallbackToEnglishKeyIcons
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FallbackToEnglishKeyIcons") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("FallbackToEnglishKeyIcons"), &re4t::cfg->bFallbackToEnglishKeyIcons))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui_DescWrapped("Game will turn keys invisible for certain unsupported keyboard languages, enabling this should make game use English keys for unsupported ones instead (requires game restart)");
					}

					// AllowReloadWithoutAiming_kbm
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "AllowReloadWithoutAiming") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("AllowReloadWithoutAiming"), &re4t::cfg->bAllowReloadWithoutAiming_kbm))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui_DescWrapped("Removes the need to be aiming the weapon before you can reload it.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_ItemSeparator2();
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("ReloadWithoutZoom"), &re4t::cfg->bReloadWithoutZoom_kbm);

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Don't zoom in when reloading without aiming.");
						ImGui_DescWrapped("Not usually recomended, since the zooming in and out masks some animation quirks when the reload ends.");
					}

					ImGui_ColumnFinish();
					ImGui::EndTable();
				}
			}

			if (Tab == MenuTab::Controller)
			{
				if (ImGui::BeginTable(Tr("Controller"), columnCount, ImGuiTableFlags_PadOuterX, ImVec2(ImGui_PageWidth(), 0)))
				{
					ImGui_ColumnInit();

					// OverrideControllerSensitivity
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "OverrideControllerSensitivity") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("OverrideControllerSensitivity"), &re4t::cfg->bOverrideControllerSensitivity);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Change the controller sensitivity. For some reason the vanilla game doesn't have an option to change it for controllers, only for the mouse.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::PushItemWidth(ImGui_PageWidthAvail() - ImGui::CalcTextSize(TrPlain("Sensitivity Slider")).x);
						ImGui::BeginDisabled(!re4t::cfg->bOverrideControllerSensitivity);
						ImGui::SliderFloat(Tr("Sensitivity Slider"), &re4t::cfg->fControllerSensitivity, 0.50f, 4.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
						ImGui::EndDisabled();
						ImGui::PopItemWidth();

						if (!re4t::cfg->bOverrideControllerSensitivity)
							re4t::cfg->fControllerSensitivity = 1.0f;
					}

					// RemoveExtraXinputDeadzone
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "RemoveExtraXinputDeadzone") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("RemoveExtraXinputDeadzone"), &re4t::cfg->bRemoveExtraXinputDeadzone);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Removes unnecessary deadzones that were added for Xinput controllers.");
					}

					// EnableDeadzoneOverride
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "EnableDeadzoneOverride") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("EnableDeadzoneOverride"), &re4t::cfg->bOverrideXinputDeadzone);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Change the Xinput controller deadzone.");
						ImGui_DescWrapped("(Unrelated to the previous option)");
						ImGui_DescWrapped("The game's default is 1, but that seems unnecessarily large, so we default to 0.4 instead.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::PushItemWidth(ImGui_PageWidthAvail() - ImGui::CalcTextSize(TrPlain("Deadzone Slider")).x);
						ImGui::BeginDisabled(!re4t::cfg->bOverrideXinputDeadzone);
						ImGui::SliderFloat(Tr("Deadzone Slider"), &re4t::cfg->fXinputDeadzone, 0.0f, 3.5f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
						ImGui::EndDisabled();
						ImGui::PopItemWidth();

						if (ImGui::IsItemEdited())
							re4t::cfg->HasUnsavedChanges = true;

						if (!re4t::cfg->bOverrideXinputDeadzone)
							re4t::cfg->fXinputDeadzone = 1.0f;
					}

					// SmoothAnalogTurning
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "SmoothAnalogTurning") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("SmoothAnalogTurning"), &re4t::cfg->bSmoothAnalogTurning);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Use analog directional input to turn when moving forwards and backwards, similar to Resident Evil 5's type A/B controls.");
					}

					// AllowReloadWithoutAiming_controller
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "AllowReloadWithoutAiming") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("AllowReloadWithoutAiming"), &re4t::cfg->bAllowReloadWithoutAiming_controller);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Removes the need to be aiming the weapon before you can reload it.");
						ImGui_DescWrapped("Warning: this will also change the reload button based on your current controller config type, since the original button is used for sprinting when not aiming.");
						
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("New reload button (Xinput):");
						ImGui::BulletText(TrPlain("Config Type I: B"));
						ImGui::BulletText(TrPlain("Config Type II & III: X"));

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_ItemSeparator2();
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("ReloadWithoutZoom"), &re4t::cfg->bReloadWithoutZoom_controller);

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Don't zoom in when reloading without aiming.");
						ImGui_DescWrapped("Not usually recomended, since the zooming in and out masks some animation quirks when the reload ends.");
					}

					ImGui_ColumnFinish();
					ImGui::EndTable();
				}
			}

			if (Tab == MenuTab::Framerate)
			{
				if (ImGui::BeginTable("Framerate", columnCount, ImGuiTableFlags_PadOuterX, ImVec2(ImGui_PageWidth(), 0)))
				{
					ImGui_ColumnInit();

					// FixFallingItemsSpeed
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixFallingItemsSpeed") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("FixFallingItemsSpeed"), &re4t::cfg->bFixFallingItemsSpeed);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Fixes the speed of falling items when using framerates other than 30FPS, making them not fall at double speed.");
					}

					// FixCompartmentsOpeningSpeed
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixCompartmentsOpeningSpeed") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("FixCompartmentsOpeningSpeed"), &re4t::cfg->bFixCompartmentsOpeningSpeed);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Fixes the speed of opening compartments such as drawers, cabinets, chests, boxes, shelves, etc.");
					}

					// FixMovingGeometrySpeed
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixMovingGeometrySpeed") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("FixMovingGeometrySpeed"), &re4t::cfg->bFixMovingGeometrySpeed);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Fixes the speed of moving geometry such as: doors, passages, gates, ceilings, etc.");
					}

					// FixTurningSpeed
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixTurningSpeed") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("FixTurningSpeed"), &re4t::cfg->bFixTurningSpeed);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Fixes speed of backwards turning when using framerates other than 30FPS.");
					}

					// FixQTE
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixQTE") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("FixQTE"), &re4t::cfg->bFixQTE);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("When running in 60 FPS, some QTEs require extremely fast button presses to work. This gets even worse in Professional difficulty, making it seem almost impossible to survive the minecart and the statue bridge QTEs.");
						ImGui_DescWrapped("This fix makes QTEs that involve rapid button presses much more forgiving.");
					}

					// FixAshleyBustPhysics
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixAshleyBustPhysics") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("FixAshleyBustPhysics"), &re4t::cfg->bFixAshleyBustPhysics);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Fixes difference between 30/60FPS on physics applied to Ashley.");
					}

					// EnableFastMath
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "EnableFastMath") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("EnableFastMath"), &re4t::cfg->bEnableFastMath))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Replaces older math functions in the game with much more optimized equivalents.");
						ImGui_DescWrapped("Experimental, can hopefully improve framerate in some areas that had dips.");
					}

					// ReplaceFramelimiter
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "ReplaceFramelimiter") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("ReplaceFramelimiter"), &re4t::cfg->bReplaceFramelimiter))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Replaces the games 60/30FPS framelimiter with our own version, which reduces CPU usage quite a lot.");
						ImGui_DescWrapped("(experimental, not known if the new framelimiter performs the same as the old one yet)");
					}

					// MultithreadFix
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "MultithreadFix") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("MultithreadFix"), &re4t::cfg->bMultithreadFix))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Enables fixes for multithreaded DirectX9, giving a slight performance boost");
						ImGui_DescWrapped("Experimental, in case you have issues with the game crashing/freezing, please try disabling this setting and playing again.");
					}

					// PrecacheModels
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "PrecacheModels") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("PrecacheModels"), &re4t::cfg->bPrecacheModels);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Forces game to fully cache all models in the level after loading in.");
						ImGui_DescWrapped("May help with framerate drops when viewing a model for the first time.");
						ImGui_DescWrapped("(not fully tested, could cause issues if level has many models to load!)");
						ImGui_DescWrapped("Changes take effect on next level load.");
					}

					ImGui_ColumnFinish();
					ImGui::EndTable();
				}
			}

			if (Tab == MenuTab::Gameplay)
			{
				if (ImGui::BeginTable(Tr("Gameplay"), columnCount, ImGuiTableFlags_PadOuterX, ImVec2(ImGui_PageWidth(), 0)))
				{
					ImGui_ColumnInit();

					// AshleyJPCameraAngles
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "AshleyJPCameraAngles") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("AshleyJPCameraAngles"), &re4t::cfg->bAshleyJPCameraAngles);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Unlocks the JP-only classic camera angles during Ashley segment.");
					}

					// SeparateWaysProfessional
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "SeparateWaysProfessional") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("SeparateWaysProfessional"), &re4t::cfg->bSeparateWaysProfessional);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Adds a menu to choose between Normal and Professional difficulty modes when starting a new game of Separate Ways.");
					}

					// EnableNTSCMode
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "EnableNTSCMode") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("EnableNTSCMode"), &re4t::cfg->bEnableNTSCMode))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Unlocks minor difficulty modifiers previously exclusive to the North American console versions of RE4.");
						ImGui_DescWrapped("Higher starting adaptive difficulty in Normal mode and Separate Ways, higher fixed difficulty in Assignment Ada, and unlocked dynamic difficulty in the Mercenaries village stage.");
						ImGui_DescWrapped("Bottle caps require 3000 points in the shooting gallery, and Easy difficulty is removed from the title menu.");
					}

					// AllowAshleySuplex
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "AllowAshleySuplex") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("AllowAshleySuplex"), &re4t::cfg->bAllowAshleySuplex);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Allows Ashley to Suplex enemies in very specific situations.");
						ImGui_DescWrapped("(previously was only possible in the initial NTSC GameCube ver., was patched out in all later ports.)");
					}

					// AllowSellingHandgunSilencer
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "AllowSellingHandgunSilencer") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("AllowSellingHandgunSilencer"), &re4t::cfg->bAllowSellingHandgunSilencer))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Allows selling the (normally unused) handgun silencer to the merchant.");
					}

					// BalancedChicagoTypewriter
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "BalancedChicagoTypewriter") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("BalancedChicagoTypewriter"), &re4t::cfg->bBalancedChicagoTypewriter))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Changes how Leon's Chicago Typewriter works:");
						ImGui_DescBulletText("Chicago Typewriter ammo can now drop from dead enemies if the weapon is in the player's inventory.");
						ImGui_DescBulletText("No longer has unlimited ammo by default. Now, unlimited ammo is part of it's exclusive upgrade.");
						ImGui_DescBulletText("Fire power greatly reduced. When fully upgraded, it reaches it's vanilla fire power (10).");
						ImGui_DescBulletText("Upgrades for it are now available in the Merchant, and all levels should be already unlocked by default.");
					}

					// FixDitmanGlitch
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixDitmanGlitch") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("FixDitmanGlitch"), &re4t::cfg->bFixDitmanGlitch);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Fixes the Ditman glitch, which would allow players to increase their walk speed.");
					}

					// UseSprintToggle
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "UseSprintToggle") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("UseSprintToggle"), &re4t::cfg->bUseSprintToggle);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Changes sprint key to act like a toggle instead of needing to be held.");
					}

					// DisableAutomaticReload
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "DisableAutomaticReload") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("DisableAutomaticReload"), &re4t::cfg->bDisableAutomaticReload);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Disables automatic reload when firing a weapon that's out of ammo.");
					}

					// RifleScreenShake
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "RifleScreenShake") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("RifleScreenShake"), &re4t::cfg->bRifleScreenShake))
						{
							re4t::cfg->HasUnsavedChanges = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui_DescWrapped("Adds a screen shake effect when firing a rifle.");
					}

					// QTE options
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "QTE disable automatic") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						// DisableQTE
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("DisableQTE"), &re4t::cfg->bDisableQTE);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Disables most of the QTEs, making them pass automatically.");

						// AutomaticMashingQTE
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("AutomaticMashingQTE"), &re4t::cfg->bAutomaticMashingQTE);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Unlike the previous option, this only automates the \"mashing\" QTEs, making them pass automatically. Prompts are still shown!");
					}

					// Matilda options
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "AllowMatildaQuickturn LimitMatildaBurst") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						// AllowMatildaQuickturn
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("AllowMatildaQuickturn"), &re4t::cfg->bAllowMatildaQuickturn);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Allows quickturning character to camera direction when wielding Matilda.");
						ImGui_DescWrapped("(only effective if MouseTurning is disabled)");

						// LimitMatildaBurst
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("LimitMatildaBurst"), &re4t::cfg->bLimitMatildaBurst);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Limit the Matilda to one three round burst per trigger pull.");
					}

					ImGui_ColumnFinish();
					ImGui::EndTable();
				}
			}

			if (Tab == MenuTab::Misc)
			{
				if (ImGui::BeginTable(Tr("Misc"), columnCount, ImGuiTableFlags_PadOuterX, ImVec2(ImGui_PageWidth(), 0)))
				{
					ImGui_ColumnInit();

					// RestoreDemoVideos
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "RestoreDemoVideos") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("RestoreDemoVideos"), &re4t::cfg->bRestoreDemoVideos);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Restores the playback of demo videos that play when the game is idle at the main menu or the \"press any key\" screen for about 20 seconds.");
						ImGui_DescWrapped("By default, the PC port only includes a single demo video (demo0.sfd/demo0eng.sfd).");
						ImGui_DescWrapped("However, if present in the BIO4/movie folder, re4_tweaks also supports playing the original GameCube videos.");
						ImGui_DescWrapped("Supported demo videos:");
						ImGui::BulletText(TrPlain("demo0_gc.sfd"));
						ImGui::BulletText(TrPlain("demo1_gc.sfd"));
						ImGui_DescBulletText("demo0.sfd/demo0eng.sfd (included in the vanilla game, and also present in the Wii version as \"demo2.sfd\")");
					}

					// RestoreAnalogTitleScroll
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "RestoreAnalogTitleScroll") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("RestoreAnalogTitleScroll"), &re4t::cfg->bRestoreAnalogTitleScroll);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Restores the ability to manipulate the background scroll of the post-new game title menu with the right analog stick or mouse movement.");
						ImGui_DescWrapped("For keyboard and mouse: Move the mouse while holding CTRL.");
					}

					// ViolenceLevelOverride
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "ViolenceLevelOverride") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						ImGui::Text(TrPlain("ViolenceLevelOverride"));

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Allows overriding the level of violence in the game.");
						ImGui_DescWrapped("Use -1 to leave as games default, 0 for low-violence mode (as used in JP/GER version), or 2 for full violence.");
						
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui::PushItemWidth(100 * 1.0f * esHook._cur_monitor_dpi);
						if (ImGui::InputInt(Tr("Violence Level Override"), &re4t::cfg->iViolenceLevelOverride))
						{
							if (re4t::cfg->iViolenceLevelOverride < -1)
								re4t::cfg->iViolenceLevelOverride = -1;

							if (re4t::cfg->iViolenceLevelOverride > 2)
								re4t::cfg->iViolenceLevelOverride = 2;

							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true; // unfortunately required as game only reads pSys from savegame during first loading screen...
						}
						ImGui::PopItemWidth();
					}

					// AllowMafiaLeonCutscenes
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "AllowMafiaLeonCutscenes") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("AllowMafiaLeonCutscenes"), &re4t::cfg->bAllowMafiaLeonCutscenes))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Allows the game to display Leon's mafia outfit (\"Special 2\") on cutscenes.");
					}

					// SkipIntroLogos
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "SkipIntroLogos SkipMenuFades") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("SkipIntroLogos"), &re4t::cfg->bSkipIntroLogos);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Whether to skip the Capcom etc intro logos when starting the game.");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui::BeginDisabled(!re4t::cfg->bSkipIntroLogos);
						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("SkipMenuFades"), &re4t::cfg->bSkipMenuFades);
						ImGui::EndDisabled();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Reduces the length of menu fades/messages (eg. 'Save/Load successful!') and skips the initial \"Resident Evil 4\" logo / \"PRESS ANY KEY\" screen.");
						ImGui_DescWrapped("(will only take effect when SkipIntroLogos is also set to true)");
					}

					// SpeedUpQuitGame
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "SpeedUpQuitGame") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("SpeedUpQuitGame"), &re4t::cfg->bSpeedUpQuitGame))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Speeds up the unnecessarily slow screen fade that takes place after you press \"Quit\" in the game's main menu.");
					}

					// AlwaysShowOriginalTitleBackground
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "AlwaysShowOriginalTitleBackground") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("AlwaysShowOriginalTitleBackground"), &re4t::cfg->bAlwaysShowOriginalTitleBackground);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("After beating the game, force the game to always show the original main menu background image of Leon and Ashley.");
					}

					// FixSilencedHandgunDescription
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "FixSilencedHandgunDescription Silencer") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("FixSilencedHandgunDescription"), &re4t::cfg->bFixSilencedHandgunDescription);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Updates the silenced handgun's item description to only mention increased critical hit chance when the handgun is fully upgraded.");
					}

					// EnableDebugMenu
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "EnableDebugMenu") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("EnableDebugMenu"), &re4t::cfg->bEnableDebugMenu))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Enables the \"tool menu\" debug menu, present inside the game but unused, and adds a few custom menu entries (\"SAVE GAME\", \"DOF / BLUR MENU\", etc).");
						ImGui_DescWrapped("Can be opened with the LT+LS button combination (or CTRL+F3 on keyboard by default).");
						ImGui_DescWrapped("If enabled on the 1.0.6 debug build it'll apply some fixes to the existing debug menu, fixing AREA JUMP etc, but won't add our custom entries due to lack of space.");
						ImGui_DescWrapped("(may have a rare chance to cause a heap corruption crash when loading a save, but if the game loads fine then there shouldn't be any chance of crashing)");
					}

					// ShowGameOutput
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "ShowGameOutput") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("ShowGameOutput"), &re4t::cfg->bShowGameOutput);

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Displays the game's original logs/debug output into a console window. (F2 by default)");

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						re4t::cfg->HasUnsavedChanges |= ImGui::Checkbox(Tr("SaveGameOutput"), &re4t::cfg->bSaveGameOutput);
						ImGui_DescWrapped("Save the game's output messages to \"game_output.log\".");
					}

					ImGui_ColumnFinish();
					ImGui::EndTable();
				}
			}

			if (Tab == MenuTab::Memory)
			{
				if (ImGui::BeginTable(Tr("Memory"), columnCount, ImGuiTableFlags_PadOuterX, ImVec2(ImGui_PageWidth(), 0)))
				{
					ImGui_ColumnInit();

					// AllowHighResolutionSFD
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "AllowHighResolutionSFD") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("AllowHighResolutionSFD"), &re4t::cfg->bAllowHighResolutionSFD))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Allocate more memory for SFD movie files, and properly scale its resolution display above 512x336.");
						ImGui_DescWrapped("Not tested beyond 1920x1080.");
					}

					// RaiseVertexAlloc
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "RaiseVertexAlloc") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("RaiseVertexAlloc"), &re4t::cfg->bRaiseVertexAlloc))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Allocate more memory for some vertex buffers.");
						ImGui_DescWrapped("This prevents a crash that can happen when playing with a high FOV.");
					}

					// RaiseInventoryAlloc
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "RaiseInventoryAlloc") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						if (ImGui::Checkbox(Tr("RaiseInventoryAlloc"), &re4t::cfg->bRaiseInventoryAlloc))
						{
							re4t::cfg->HasUnsavedChanges = true;
							NeedsToRestart = true;
						}

						ImGui_ItemSeparator();

						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));
						ImGui_DescWrapped("Allocate more memory for the inventory screen, preventing crashes with high-poly models inside ss_pzzl.dat.");
					}

					ImGui_ColumnFinish();
					ImGui::EndTable();
				}
			}

			if (Tab == MenuTab::Hotkeys)
			{
				float btn_size_x = 150 * esHook._cur_monitor_dpi;

				if (ImGui::BeginTable("HotkeysTop", 1, ImGuiTableFlags_PadOuterX, ImVec2(ImGui_PageWidth(), 0)))
				{
					ImGui::TableNextColumn();

					ImGui_BeginBackground();
					ImGui::BeginGroup();
					ImGui_DescWrapped("Key combinations for various re4_tweaks features.");
					ImGui_DescWrapped("Most keys can be combined (requiring multiple to be pressed at the same time). To combine, hold one key and press another at the same time.");
					ImGui_DescWrapped("(Press \"Save\" for changes to take effect.)");
					ImGui::EndGroup();
					ImGui_EndBackground();

					ImGui::EndTable();
				}

				ImGui::Dummy(ImVec2(0.0f, 10.0f));

				if (ImGui::BeginTable(Tr("Hotkeys"), columnCount, ImGuiTableFlags_PadOuterX, ImVec2(ImGui_PageWidth(), 0)))
				{
					ImGui_ColumnInit();

					// cfgMenu 
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "config menu") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						ImGui_DescWrapped("Key combination to open the re4_tweaks config menu");
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::PushID(1);
						if (ImGui::Button(re4t::cfg->sConfigMenuKeyCombo.c_str(), ImVec2(btn_size_x, 0)))
						{
							re4t::cfg->HasUnsavedChanges = true;
							CreateThreadAutoClose(0, 0, (LPTHREAD_START_ROUTINE)&ImGui_SetHotkeyComboThread, &re4t::cfg->sConfigMenuKeyCombo, 0, NULL);
						}
						ImGui::PopID();

						ImGui::SameLine();

						ImGui_DescWrapped("Open config menu");
					}

					// Console
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "debug console") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						ImGui_DescWrapped("Key combination to open the re4_tweaks debug console");
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::PushID(2);
						if (ImGui::Button(re4t::cfg->sConsoleKeyCombo.c_str(), ImVec2(btn_size_x, 0)))
						{
							re4t::cfg->HasUnsavedChanges = true;
							CreateThreadAutoClose(0, 0, (LPTHREAD_START_ROUTINE)&ImGui_SetHotkeyComboThread, &re4t::cfg->sConsoleKeyCombo, 0, NULL);
						}
						ImGui::PopID();

						ImGui::SameLine();

						ImGui_DescWrapped("Open console");
					}

					// Inv flip 
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "inventory flip") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						ImGui_DescWrapped("Key bindings for flipping items in the inventory screen when using keyboard and mouse.");
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui_DescWrapped("Normally, you can only rotate them with the keyboard, not flip them. Flipping was possible in the old PC port and is possible using a controller.");
						ImGui::Spacing();
						ImGui::BulletText(TrPlain("Key combinations not supported"));
						ImGui::Spacing();
						
						if (ImGui::BeginTable("inv flip", 2, 0, ImVec2(ImGui_PageWidth(), 0)))
						{
							ImGui::TableNextColumn();
							ImGui::Spacing();

							// UP
							ImGui_DescWrapped("Flip UP");
							ImGui::PushID(3);
							if (ImGui::Button(re4t::cfg->sFlipItemUp.c_str(), ImVec2(btn_size_x, 0)))
							{
								re4t::cfg->HasUnsavedChanges = true;
								CreateThreadAutoClose(0, 0, (LPTHREAD_START_ROUTINE)&ImGui_SetHotkeyThread, &re4t::cfg->sFlipItemUp, 0, NULL);
							}
							ImGui::PopID();

							ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

							// DOWN
							ImGui_DescWrapped("Flip DOWN");
							ImGui::PushID(4);
							if (ImGui::Button(re4t::cfg->sFlipItemDown.c_str(), ImVec2(btn_size_x, 0)))
							{
								re4t::cfg->HasUnsavedChanges = true;
								CreateThreadAutoClose(0, 0, (LPTHREAD_START_ROUTINE)&ImGui_SetHotkeyThread, &re4t::cfg->sFlipItemDown, 0, NULL);
							}
							ImGui::PopID();

							ImGui::TableNextColumn();

							// LEFT
							ImGui_DescWrapped("Flip LEFT");
							ImGui::PushID(5);
							if (ImGui::Button(re4t::cfg->sFlipItemLeft.c_str(), ImVec2(btn_size_x, 0)))
							{
								re4t::cfg->HasUnsavedChanges = true;
								CreateThreadAutoClose(0, 0, (LPTHREAD_START_ROUTINE)&ImGui_SetHotkeyThread, &re4t::cfg->sFlipItemLeft, 0, NULL);
							}
							ImGui::PopID();

							ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

							// RIGHT
							ImGui_DescWrapped("Flip RIGHT");
							ImGui::PushID(6);
							if (ImGui::Button(re4t::cfg->sFlipItemRight.c_str(), ImVec2(btn_size_x, 0)))
							{
								re4t::cfg->HasUnsavedChanges = true;
								CreateThreadAutoClose(0, 0, (LPTHREAD_START_ROUTINE)&ImGui_SetHotkeyThread, &re4t::cfg->sFlipItemRight, 0, NULL);
							}
							ImGui::PopID();

							ImGui::EndTable();
						}
					}

					// QTE 
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "QTE") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						ImGui_DescWrapped("Key bindings for QTE keys when playing with keyboard and mouse.");
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui_DescWrapped("Unlike the \"official\" way of rebinding keys through usrpInput.ini, this option also changes the on-screen prompt to properly match the selected key.");
						ImGui::BulletText(TrPlain("Key combinations not supported"));
						ImGui::Spacing();

						if (ImGui::BeginTable("qtekey", 2, 0, ImVec2(ImGui_PageWidth(), 0)))
						{
							ImGui::TableNextColumn();
							ImGui::Spacing();

							// QTE1
							ImGui_DescWrapped("QTE key 1");
							ImGui::PushID(7);
							if (ImGui::Button(re4t::cfg->sQTE_key_1.c_str(), ImVec2(btn_size_x, 0)))
							{
								re4t::cfg->HasUnsavedChanges = true;
								CreateThreadAutoClose(0, 0, (LPTHREAD_START_ROUTINE)&ImGui_SetHotkeyThread, &re4t::cfg->sQTE_key_1, 0, NULL);
							}
							ImGui::PopID();

							ImGui::TableNextColumn();

							// QTE2
							ImGui_DescWrapped("QTE key 2");
							ImGui::PushID(8);
							if (ImGui::Button(re4t::cfg->sQTE_key_2.c_str(), ImVec2(btn_size_x, 0)))
							{
								re4t::cfg->HasUnsavedChanges = true;
								CreateThreadAutoClose(0, 0, (LPTHREAD_START_ROUTINE)&ImGui_SetHotkeyThread, &re4t::cfg->sQTE_key_2, 0, NULL);
							}
							ImGui::PopID();

							ImGui::EndTable();
						}
					}

					// Debug menu
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "debug menu") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						ImGui_DescWrapped("Key combination to make the \"tool menu\" debug menu appear.");
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui_DescWrapped("Requires EnableDebugMenu to be enabled.");
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::PushID(9);
						if (ImGui::Button(re4t::cfg->sDebugMenuKeyCombo.c_str(), ImVec2(btn_size_x, 0)))
						{
							re4t::cfg->HasUnsavedChanges = true;
							CreateThreadAutoClose(0, 0, (LPTHREAD_START_ROUTINE)&ImGui_SetHotkeyComboThread, &re4t::cfg->sDebugMenuKeyCombo, 0, NULL);
						}
						ImGui::PopID();

						ImGui::SameLine();

						ImGui_DescWrapped("Open debug menu");
					}

					// MouseTurningModifier
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "MouseTurningModifier") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						ImGui_DescWrapped("MouseTurning camera modifier.");
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui_DescWrapped("When holding this key combination, MouseTurning is temporarily activated/deactivated.");
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::PushID(10);
						if (ImGui::Button(re4t::cfg->sMouseTurnModifierKeyCombo.c_str(), ImVec2(btn_size_x, 0)))
						{
							re4t::cfg->HasUnsavedChanges = true;
							CreateThreadAutoClose(0, 0, (LPTHREAD_START_ROUTINE)&ImGui_SetHotkeyComboThread, &re4t::cfg->sMouseTurnModifierKeyCombo, 0, NULL);
						}
						ImGui::PopID();

						ImGui::SameLine();

						ImGui_DescWrapped("MouseTurning modifier");
					}

					// JetSkiTricks 
					if ((ImGuiI18n_FilterMatch(OptionsFilter, "JetSkiTricks") && OptionsFilter.IsActive()) || !OptionsFilter.IsActive())
					{
						ImGui_ColumnSwitch();

						ImGui_DescWrapped("Key combination for jump tricks during Jet-ski sequence (normally RT+LT on controller)");
						ImGui::Dummy(ImVec2(10, 10 * esHook._cur_monitor_dpi));

						ImGui::PushID(11);
						if (ImGui::Button(re4t::cfg->sJetSkiTrickCombo.c_str(), ImVec2(btn_size_x, 0)))
						{
							re4t::cfg->HasUnsavedChanges = true;
							CreateThreadAutoClose(0, 0, (LPTHREAD_START_ROUTINE)&ImGui_SetHotkeyComboThread, &re4t::cfg->sJetSkiTrickCombo, 0, NULL);
						}
						ImGui::PopID();

						ImGui::SameLine();

						ImGui_DescWrapped("Trick while riding Jet-ski");
					}

					ImGui_ColumnFinish();
					ImGui::EndTable();
				}
			}

			if (Tab == MenuTab::Trainer)
			{
				Trainer_RenderUI(columnCount);
			}

			if (Tab == MenuTab::About)
			{
				About_RenderUI();
			}

			ImGui::PopStyleVar();

			ImGui::EndChild();
		}

		// ── 右下角拖拽把手
		// 这扇面板一直能拖右下角改大小，但画面上没有任何提示。
		// 画成一个「L」形包角：两条线分别平行于右边和下边，离边距离取同一个数，
		// 这样横竖的留白在视觉上必然一模一样（斜线包角会让人觉得一边出界、一边有空隙）。
		// 位置再做一次视口夹取，窗口被撑到屏幕外时把手也不会跑到画外去。
		{
			const ImGuiViewport* vp = ImGui::GetMainViewport();
			const ImVec2 wpos = ImGui::GetWindowPos();
			const ImVec2 wsize = ImGui::GetWindowSize();

			const float fRight = wpos.x + wsize.x < vp->Pos.x + vp->Size.x ? wpos.x + wsize.x : vp->Pos.x + vp->Size.x;
			const float fBottom = wpos.y + wsize.y < vp->Pos.y + vp->Size.y ? wpos.y + wsize.y : vp->Pos.y + vp->Size.y;
			const ImVec2 rightBottom(fRight, fBottom);

			const float fDpiGrip = esHook._cur_monitor_dpi;
			const float fInset = 5.0f * fDpiGrip;    // 离右边缘 / 下边缘的距离，两边同一个值
			const float fLen = 12.0f * fDpiGrip;     // 每条臂的长度
			const float fThick = 1.2f * fDpiGrip;

			const ImVec2 corner(rightBottom.x - fInset, rightBottom.y - fInset);
			const ImU32 col = ImColor(165, 60, 92, 110);

			ImDrawList* dl = ImGui::GetForegroundDrawList();

			// 竖臂（贴右边）
			dl->AddLine(ImVec2(corner.x, corner.y - fLen), ImVec2(corner.x, corner.y), col, fThick);
			// 横臂（贴下边）
			dl->AddLine(ImVec2(corner.x - fLen, corner.y), ImVec2(corner.x, corner.y), col, fThick);
		}

		ImGui::End();
	}
}

void ShowCfgMenuTip()
{
	if (!bCfgMenuOpen)
	{
		const ImGuiViewport* viewport = ImGui::GetMainViewport();
		ImGui::SetNextWindowPos(ImVec2(20, viewport->Pos.y + 20));
		ImGui::SetNextWindowBgAlpha(0.5);

		ImGui::Begin("cfgMenuTip", nullptr, ImGuiWindowFlags_NoDecoration |
			ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoInputs |
			ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing);

		std::string tooltip = std::string(TrPlain("RE4 Tweaks Reloaded: Press ")) + re4t::cfg->sConfigMenuKeyCombo.c_str() + std::string(TrPlain(" to open the configuration menu"));

		ImGui::TextUnformatted(tooltip.data());

		ImGui::End();
	}
}
