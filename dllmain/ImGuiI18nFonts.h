// 菜单字体图集构建：每个语种单独一套 ImFont
//   拉丁层（内置 IBM Plex：字母/数字/符号/全角）
// + 该语种系统字体（CJK 标点、假名、汉字，全部来自同一款字体，大小天然协调）
// + 图标
// 切换语言时由 ImGuiI18n_ApplyFont() 把 io.FontDefault 指向对应的一套。
//
// 关键点：拉丁层的字形范围**不含假名区**（0x3000-0x30FF 里的假名部分）。
// 早期版本让内置 IBM Plex 占住假名，汉字再由中国/日本字体补，导致日语界面里
// 汉字明显比假名大一号（两套字体字面大小不同）。现在假名与汉字都交给当地字体。
#pragma once
#include <string>
#include <vector>
#include <windows.h>
#include "imgui.h"
#include "ImGuiI18n.h"
#include "ImGuiI18nItems.h"
#include "ImGuiI18nGameData.h"

inline void ImGuiI18n_BuildFontAtlases(ImGuiIO& io, float fFontSize,
	const void* pLatinData, int nLatinSize, bool bLatinCompressed,
	const void* pIconData, int nIconSize, int nIconMin, int nIconMax)
{
	// 把物品名、房间名、标志位说明等游戏内名词的字形也并进各语种图集
	ImGuiI18n_ExtraCpsHook() = &ImGuiI18n_CollectAllCps;

	io.Fonts->Clear();
	io.Fonts->TexDesiredWidth = (fFontSize <= 24.0f) ? 2048 : 4096;

	// 拉丁层范围：字母、西欧符号、拉丁扩展、通用标点、箭头、符号、全角。
	// 故意不含 0x3000-0x30FF，把 CJK 标点与假名让给当地字体。
	static const ImWchar latRanges[] =
	{
		0x0020, 0x00FF, // 拉丁字母、西欧符号（ñ ü ß « » ¿ ¡ 等）
		0x0100, 0x017F, // 拉丁扩展-A（œ ł ș 等）
		0x2000, 0x206F, // 通用标点（… “ ” „ ‹ › 等）
		0x2190, 0x21FF, // 箭头
		0x2460, 0x24FF, // 带圈数字
		0x25A0, 0x27BF, // 几何图形、★ 等符号
		0xFF00, 0xFFEF, // 全角字符
		0
	};

	// 各语种系统字体相对拉丁层的“烘焙字号”比例。
	// 内置的 IBM Plex 字面偏小，而日文/中文字体字面率很高（汉字接近正方形、
	// 假名占满全角），同一字号下会显得整屏字大一圈、很挤。
	// 用比例把语种字体单独缩小，拉丁层的字号与行高保持不变，版面不会跳动。
	//   日语 0.86：字面面积与简体中文槽基本相等（直 14×14 → 13×13，中文 14×12），
	//              假名也随之回到和上一版相近的大小。
	static const float aSlotRasterScale[I18N_FONT_SLOT_COUNT] =
	{
		1.00f, // LATIN
		0.86f, // JA
		0.97f, // KO
		1.00f, // ZH_CN
		1.00f, // ZH_TW
	};

	// 各语种专用字体：第一款作主字体，其余按顺序补它没有的字
	static const char* const aJaFonts[] =
	{
		"C:\\Windows\\Fonts\\YuGothM.ttc",      // 游ゴシック Medium（Win10/11 默认日文界面字体）
		"C:\\Windows\\Fonts\\meiryo.ttc",       // 明伦
		"C:\\Windows\\Fonts\\YuGothR.ttc",      // 游ゴシック Regular
		"C:\\Windows\\Fonts\\msgothic.ttc",     // MS ゴシック
		"C:\\Windows\\Fonts\\BIZ-UDGothicR.ttf",// BIZ UDゴシック
		"C:\\Windows\\Fonts\\BIZ-UDGothicB.ttf",
	};
	static const char* const aKoFonts[] =
	{
		"C:\\Windows\\Fonts\\malgun.ttf",      // 맑은 고딕（Win10/11 默认韩文界面字体）
		"C:\\Windows\\Fonts\\malgunbd.ttf",    // 맑은 고딕 Bold
		"C:\\Windows\\Fonts\\malgunsl.ttf",    // 맑은 고딕 Semilight
		"C:\\Windows\\Fonts\\gulim.ttc",       // 굴림
		"C:\\Windows\\Fonts\\batang.ttc",      // 바탕
	};
	static const char* const aZhCnFonts[] =
	{
		"C:\\Windows\\Fonts\\msyh.ttc",         // 微软雅黑
		"C:\\Windows\\Fonts\\msyh.ttf",
		"C:\\Windows\\Fonts\\msyhl.ttc",        // 微软雅黑 Light
		"C:\\Windows\\Fonts\\simhei.ttf",       // 黑体
		"C:\\Windows\\Fonts\\Deng.ttf",         // 等线
		"C:\\Windows\\Fonts\\simsun.ttc",       // 宋体
	};
	static const char* const aZhTwFonts[] =
	{
		"C:\\Windows\\Fonts\\msjh.ttc",         // 微軟正黑體
		"C:\\Windows\\Fonts\\msjhl.ttc",        // 微軟正黑體 Light
		"C:\\Windows\\Fonts\\MingLiU.ttc",      // 細明體
		"C:\\Windows\\Fonts\\simsun.ttc",       // 宋体（兜底，字形为简体但至少有字）
	};
	// 各语种专用字体全部缺失时的通用兜底（字形不一定地道，但不会出现方块）
	static const char* const aFallbackFonts[] =
	{
		"C:\\Windows\\Fonts\\msyh.ttc",
		"C:\\Windows\\Fonts\\msjh.ttc",
		"C:\\Windows\\Fonts\\YuGothM.ttc",
		"C:\\Windows\\Fonts\\simhei.ttf",
		"C:\\Windows\\Fonts\\MingLiU.ttc",
		"C:\\Windows\\Fonts\\simsun.ttc",
	};

	struct SlotSpec
	{
		int nSlot;
		int nLang;
		const char* const* pFonts;
		int nCount;
	};
	const SlotSpec aSpecs[I18N_FONT_SLOT_COUNT] =
	{
		{ I18N_FONT_LATIN,  I18N_LANG_ENGLISH,  nullptr,    0 },
		{ I18N_FONT_JA,     I18N_LANG_JAPANESE, aJaFonts,   (int)(sizeof(aJaFonts) / sizeof(aJaFonts[0])) },
		{ I18N_FONT_KO,     I18N_LANG_KOREAN,   aKoFonts,   (int)(sizeof(aKoFonts) / sizeof(aKoFonts[0])) },
		{ I18N_FONT_ZH_CN,  I18N_LANG_ZH_CN,    aZhCnFonts, (int)(sizeof(aZhCnFonts) / sizeof(aZhCnFonts[0])) },
		{ I18N_FONT_ZH_TW,  I18N_LANG_ZH_TW,    aZhTwFonts, (int)(sizeof(aZhTwFonts) / sizeof(aZhTwFonts[0])) },
	};

	// 整套字体共用的拉丁底：行高、字母、数字、符号与英文版完全一致，
	// 切换语言时版面不会跳动。
	auto AddLatinBase = [&]() -> ImFont*
	{
		ImFontConfig cfg;
		cfg.FontDataOwnedByAtlas = false;
		if (bLatinCompressed)
			return io.Fonts->AddFontFromMemoryCompressedTTF(pLatinData, nLatinSize, fFontSize, &cfg, latRanges);
		return io.Fonts->AddFontFromMemoryTTF((void*)pLatinData, nLatinSize, fFontSize, &cfg, latRanges);
	};

	auto AddMergeFile = [&](const char* szPath, const ImWchar* pRanges, float fSize) -> bool
	{
		if (szPath == nullptr || pRanges == nullptr)
			return false;
		if (GetFileAttributesA(szPath) == INVALID_FILE_ATTRIBUTES)
			return false;
		ImFontConfig cfg;
		cfg.MergeMode = true;
		cfg.PixelSnapH = true;
		cfg.FontNo = 0;
		return io.Fonts->AddFontFromFileTTF(szPath, fSize, &cfg, pRanges) != nullptr;
	};

	// 图标字体必须并进每一套字体，否则切换语言后菜单图标会消失。
	// 注意：ImGui 要到 Build() 时才读取字形范围数组，所以必须用静态存储，
	// 不能用在栈上创建的临时数组（否则 Build 时指针已失效，图标会全部变成问号）。
	static ImWchar aIconRanges[3] = { 0, 0, 0 };
	aIconRanges[0] = (ImWchar)nIconMin;
	aIconRanges[1] = (ImWchar)nIconMax;
	aIconRanges[2] = 0;

	auto AddIcons = [&]()
	{
		if (pIconData == nullptr || nIconSize <= 0)
			return;
		ImFontConfig cfg;
		cfg.MergeMode = true;
		cfg.PixelSnapH = true;
		cfg.GlyphOffset.y = 2;
		cfg.FontDataOwnedByAtlas = false;
		io.Fonts->AddFontFromMemoryTTF((void*)pIconData, nIconSize, fFontSize, &cfg, aIconRanges);
	};

	ImFont** aOut = ImGuiI18n_FontSlots();
	for (int i = 0; i < I18N_FONT_SLOT_COUNT; i++)
		aOut[i] = nullptr;

	bool* aSlotCJK = ImGuiI18n_SlotCJK();
	for (int i = 0; i < I18N_FONT_SLOT_COUNT; i++)
		aSlotCJK[i] = false;

	for (int nSpec = 0; nSpec < I18N_FONT_SLOT_COUNT; nSpec++)
	{
		const SlotSpec& spec = aSpecs[nSpec];

		ImFont* pBase = AddLatinBase();
		if (pBase == nullptr)
			continue;

		if (spec.pFonts != nullptr && spec.nCount > 0)
		{
			// 该语种译文 + 全部语言名 + CJK 标点/假名整段。
			// 必须每个槽各存一份静态 vector：ImGui 要到 Build() 时才读取这个数组，
			// 若循环里复用同一个 buffer 并在下一轮 clear，先前槽的指针就会失效。
			static std::vector<ImWchar> aLangRanges[I18N_FONT_SLOT_COUNT];
			std::vector<ImWchar>& langRanges = aLangRanges[spec.nSlot];
			langRanges.clear();
			ImGuiI18n_CollectGlyphRangesForLanguage(spec.nLang, langRanges);

			int nLoaded = 0;
			const float fCjkSize = fFontSize * aSlotRasterScale[spec.nSlot];
			for (int i = 0; i < spec.nCount; i++)
				if (AddMergeFile(spec.pFonts[i], langRanges.data(), fCjkSize))
					nLoaded++;

			// 主字体缺失的个别字（如日语字体没有的简体专用字）由通用兜底补
			for (const char* pFb : aFallbackFonts)
				AddMergeFile(pFb, langRanges.data(), fCjkSize);

			aSlotCJK[spec.nSlot] = (nLoaded > 0);
		}
		else
		{
			// 拉丁槽：补重音字母（œ ł ș 等），以及语言名里可能出现的其他文字
			for (const char* pFb : aFallbackFonts)
				AddMergeFile(pFb, latRanges, fFontSize);
		}

		AddIcons();
		aOut[spec.nSlot] = pBase;
	}

	// 一个 CJK 字体都没有时只保留拉丁语系，避免满屏方块
	ImGuiI18n_CJKFontLoaded() =
		(aSlotCJK[I18N_FONT_JA] || aSlotCJK[I18N_FONT_KO] || aSlotCJK[I18N_FONT_ZH_CN] || aSlotCJK[I18N_FONT_ZH_TW]);

	// 保存的语言在本机没有对应字体时回退英语
	if (!ImGuiI18n_LanguageAvailable(ImGuiI18n_Language()))
		ImGuiI18n_Language() = I18N_LANG_ENGLISH;

	ImGuiI18n_ApplyFont();
}