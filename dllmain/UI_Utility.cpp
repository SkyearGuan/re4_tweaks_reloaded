#include "dllmain.h"
#include "UI_Utility.h"
#include "input.hpp"
#include <stack>
#include "ConsoleWnd.h"
#include "Settings.h"
#include "ImGuiI18n.h"
#include <imgui/imgui_internal.h>
#include <FAhashes.h>

MenuTab Tab = MenuTab::Display;
TrainerTab CurTrainerTab = TrainerTab::Patches;
ImGuiTextFilterCustom OptionsFilter;

void ImGui_ItemSeparator()
{
	// ImGui::Separator() doesn't work inside tables?

	ImDrawList* drawList = ImGui::GetWindowDrawList();
	ImVec2 p0 = ImGui::GetCursorScreenPos();

	drawList->AddLine(ImVec2(p0.x, p0.y), ImVec2(p0.x + ImGui::GetContentRegionAvail().x, p0.y), ImGui::GetColorU32(ImGuiCol_Separator));
}

void ImGui_ItemSeparator2()
{
	// 以前是一条 3px 的深玫红粗条，不吃主题色，夹在灰细线中间显得又粗又跳。
	// 现在跟 ImGui_ItemSeparator 完全同一套：1px、用 Separator 那个灰，
	// 两处看起来就是同一种线，也不再需要跟主题走。
	ImGui_ItemSeparator();
}

// Customized version that puts the label inside the inputbox
bool ImGuiTextFilterCustom::Draw2(const char* label, float width) {
	if (width != 0.0f)
		ImGui::SetNextItemWidth(width);

	// 输入文字的内边距由全局 FramePadding 统一给（见 ApplyImGuiTheme），
	// 这里不再单独加，免得搜索框比别的输入框更宽一截。
	std::string id = std::string("##Input_") += label;
	bool value_changed = ImGui::InputTextWithHint(id.c_str(), label, InputBuf, IM_ARRAYSIZE(InputBuf));

	if (value_changed)
		Build();

	// 搜索框的悬停提示统一在这里给，所有搜索框（设置页、修改器、日志）共用一套文案，
	// 避免各处调用点各写一份、漏写或写死英文。
	if (ImGui::IsItemHovered())
		ImGui::SetTooltip(TrPlain("Search for options in this tab"));

	return value_changed;
}

ImColor itmbgColor = ImColor(25, 20, 20, 166);
int itemIdx = -1;

static float g_fPageContentWidth = 0.0f;

void ImGui_SetPageContentWidth(float width)
{
	g_fPageContentWidth = width;
}

float ImGui_PageWidth()
{
	// 没设过（如调试窗口这种不走配置菜单的界面）就退回可用宽度
	if (g_fPageContentWidth <= 1.0f)
		return ImGui::GetContentRegionAvail().x;

	return g_fPageContentWidth;
}

float ImGui_PageWidthAvail()
{
	const float fAvail = ImGui::GetContentRegionAvail().x;

	if (g_fPageContentWidth <= 1.0f)
		return fAvail;

	return fAvail < g_fPageContentWidth ? fAvail : g_fPageContentWidth;
}

void ImGui_SyncPageContentWidth()
{
	const ImGuiStyle& style = ImGui::GetStyle();

	// 用窗口宽度而不是「可用宽度 + 滚动条状态」来算：可用宽度要等一帧才知道
	// 滚动条到底占没占位，切到一个高矮不同的标签页时，第一帧会沿用上一页的
	// 状态画出来，第二帧再纠正回去，看起来就是内容忽然横移一下。
	// 窗口宽度只跟面板尺寸有关，同一个窗口每帧算出来都一样。
	const float fAvail = ImGui::GetContentRegionAvail().x;
	float fW = ImGui::GetWindowWidth() - style.WindowPadding.x * 2.0f - style.ScrollbarSize;

	// 永远给滚动条留一条位置：有滚动条时正好等于可用宽度，没有时略微收窄
	if (fW < 1.0f || fW > fAvail)
		fW = fAvail;

	ImGui_SetPageContentWidth(fW);
}

void ImGui_SyncPageContentWidthForChild()
{
	// 调用方（修改器页）在 BeginChild 时把左右内边距压成了 0，所以子窗口的
	// 可用宽度本身就已经等于父级页面宽度。这里直接沿用，不再二次扣内边距：
	// 多扣一层会让这一页比别的页窄一截、左边缘还会多缩进一段。
	const float fAvail = ImGui::GetContentRegionAvail().x;
	float fW = ImGui_PageWidth();

	if (fW < 1.0f || fW > fAvail)
		fW = fAvail;

	ImGui_SetPageContentWidth(fW);
}

std::vector<float> columnLastY;

ImVec4 ImGui_DescColor()
{
	// 选项下面那段说明文字。原来是 0.62 的灰，在透光面板上几乎糊成一片，
	// 提到 0.80：仍然明显低于正文的纯白，层级还在，但完全看得清。
	return ImVec4(0.80f, 0.80f, 0.83f, 1.0f);
}

void ImGui_DescWrapped(const char* text)
{
	if (text == nullptr)
		return;

	ImGui::PushStyleColor(ImGuiCol_Text, ImGui_DescColor());
	ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + ImGui_PageWidthAvail());
	ImGui::TextUnformatted(TrPlain(text));   // 传进来的是英文原文，这里统一查表翻译
	ImGui::PopTextWrapPos();
	ImGui::PopStyleColor();
}

void ImGui_DescBulletText(const char* text)
{
	if (text == nullptr)
		return;

	ImGui::PushStyleColor(ImGuiCol_Text, ImGui_DescColor());
	ImGui::Bullet();
	ImGui::SameLine();
	ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + ImGui_PageWidthAvail());
	ImGui::TextUnformatted(TrPlain(text));
	ImGui::PopTextWrapPos();
	ImGui::PopStyleColor();
}

// 所有搜索框右侧的清空按钮共用这一个：同高正方形、用输入框那套底色（不用亮红），
// 图标是 ×（原来的退格图标在小尺寸下糊成一团），并且带「清空」悬停提示。
// 之前各处要么用 SmallButton 没提示，要么和输入框零间隙糊在一起。
bool ImGui_SearchClearButton(float width, float height, int nSlot)
{
	const float fH = height > 0.0f ? height : ImGui::GetFrameHeight();
	const float fW = width > 0.0f ? width : fH;

	ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.20f, 0.22f, 0.27f, 1.00f));
	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.44f, 0.13f, 0.23f, 1.00f));
	ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.74f, 0.05f, 0.13f, 1.00f));

	// 字符 × 在这个字号下基线总是偏一点，塞进方框看着不对齐。
	// 所以按钮不画字，叉自己用两条线画在按钮矩形的几何中心上。
	// ID 按槽位区分：同一个窗口里可能有两个搜索框（修改器、日志页），
	// 都用同一个字符串会撞 ID，悬停和点击会互相串。
	char szId[32];
	snprintf(szId, sizeof(szId), "##searchclear%d", nSlot);
	const bool bClicked = ImGui::Button(szId, ImVec2(fW, fH));

	ImGui::PopStyleColor(3);

	const bool bHot = ImGui::IsItemHovered();
	const ImVec2 mn = ImGui::GetItemRectMin();
	const ImVec2 mx = ImGui::GetItemRectMax();
	const ImVec2 center((mn.x + mx.x) * 0.5f, (mn.y + mx.y) * 0.5f);

	const float fArm = fH * 0.17f;                       // 叉的半边长
	const float fThick = fH * 0.06f > 1.2f ? fH * 0.06f : 1.2f;
	const ImU32 col = bHot ? ImColor(245, 235, 238, 255) : ImColor(196, 190, 194, 255);

	ImDrawList* dl = ImGui::GetWindowDrawList();
	dl->AddLine(ImVec2(center.x - fArm, center.y - fArm), ImVec2(center.x + fArm, center.y + fArm), col, fThick);
	dl->AddLine(ImVec2(center.x - fArm, center.y + fArm), ImVec2(center.x + fArm, center.y - fArm), col, fThick);

	if (ImGui::IsItemHovered())
		ImGui::SetTooltip(TrPlain("Clear"));

	return bClicked;
}

void ImGui_ColumnInit()
{
	itemIdx = -1;

	columnLastY.clear();
	columnLastY.resize(ImGui::TableGetColumnCount());

	ImGui::TableNextColumn();
}

std::stack<ImDrawListSplitter> bgSplitters;

// ImGui_BeginBackground & ImGui_EndBackground:
// Draw a background behind/below an item (or an ImGui Group) by splitting the drawList.
// Supports nested background inside of each other.
void ImGui_BeginBackground()
{
	ImDrawList* drawList = ImGui::GetWindowDrawList();
	bgSplitters.emplace();
	bgSplitters.top().Split(drawList, 2);
	bgSplitters.top().SetCurrentChannel(drawList, 1);
}

void ImGui_EndBackground(float extraMargin, float rounding, bool fillX, ImColor bgCol)
{
	if (bgSplitters.empty())
		return;

	ImVec2 groupMin = ImGui::GetItemRectMin();
	ImVec2 groupMax = ImGui::GetItemRectMax();

	ImDrawList* drawList = ImGui::GetWindowDrawList();

	if (fillX)
		groupMax.x = groupMin.x + ImGui::GetContentRegionAvail().x;

	// 每个选项背后那块「卡片」就是这里画的。它的 alpha 跟着「组件背景不透明度」
	// 一起走，否则面板和小方框都能调透，只有这一层大色块永远是实心的。
	ImColor bg = bgCol;
	bg.Value.w *= re4t::cfg->fMenuFrameOpacity;

	bgSplitters.top().SetCurrentChannel(drawList, 0);

	drawList->AddRectFilled(ImVec2(groupMin.x - extraMargin, groupMin.y - extraMargin), ImVec2(groupMax.x + extraMargin, groupMax.y + extraMargin), bg, rounding, ImDrawCornerFlags_All);

	bgSplitters.top().Merge(drawList);
	bgSplitters.top().Clear();
	bgSplitters.pop();
}

void ImGui_ColumnSwitch()
{
	if (itemIdx >= 0)
	{
		ImGui::EndGroup();
		ImGui_EndBackground();

		ImGui::Dummy(ImVec2(10, 25));
		columnLastY[ImGui::TableGetColumnIndex()] = ImGui::GetCursorPos().y;
	}

	itemIdx++;

	// Insert new item into smallest column
	auto smallestColumn = std::min_element(columnLastY.begin(), columnLastY.end());
	int smallestColumnIdx = std::distance(columnLastY.begin(), smallestColumn);

	ImGui::TableSetColumnIndex(smallestColumnIdx);

	// Restore columnLastY for every item but the first on each column
	if (itemIdx > (ImGui::TableGetColumnCount() - 1))
		ImGui::SetCursorPosY(columnLastY[ImGui::TableGetColumnIndex()]);

	ImGui_BeginBackground();
	ImGui::BeginGroup();
}

void ImGui_ColumnFinish()
{
	if (itemIdx <= -1)
		return;

	ImGui::EndGroup();
	ImGui_EndBackground();
	ImGui::Dummy(ImVec2(10, 25));
}

void ImGui_SetHotkey(std::string* cfgHotkey, bool supportsCombo)
{
	unsigned int HotkeyVK1 = 0;
	unsigned int HotkeyVK2 = 0;

	std::string OrigHotkeyCombo = *cfgHotkey;
	std::string FinalHotkeyCombo;

	// Hacky way to change ImGui's current button label
	*cfgHotkey = "Press any key...";

	bool waitingforkey = true;

	while (waitingforkey) {
		for (unsigned int Key1 = 0; Key1 < 256; Key1++)
		{
			while (pInput->is_key_down(Key1)) {
				HotkeyVK1 = Key1;

				if (supportsCombo)
				{
					for (unsigned int Key2 = 0; Key2 < 256; Key2++)
					{
						if (pInput->is_key_down(Key2) && (Key2 != Key1))
						{
							HotkeyVK2 = Key2;
						}
					}
				}
				waitingforkey = false;
			}
		}
	}

	// Clear the second hotkey if they're the same.
	// I've had that happen before due to deadkey weirdness.
	if (HotkeyVK1 == HotkeyVK2)
		HotkeyVK2 = 0;

	#ifdef VERBOSE
	con.log("HotkeyVK1 = %d", HotkeyVK1);
	con.log("HotkeyVK2 = %d", HotkeyVK2);
	#endif

	// Check if our KeyMap function is able to identify the key names, restore the original combo if not.
	// As of now, there's no popup informing the user that the key is unsupported. TODO: Add popup?
	if (HotkeyVK2 > 0)
	{
		if (pInput->key_name_from_vk(HotkeyVK1).empty() || pInput->key_name_from_vk(HotkeyVK2).empty())
		{
			*cfgHotkey = OrigHotkeyCombo;
			return;
		}
		else
			FinalHotkeyCombo = pInput->key_name_from_vk(HotkeyVK1) + "+" + pInput->key_name_from_vk(HotkeyVK2);
	}
	else
	{
		if (pInput->key_name_from_vk(HotkeyVK1).empty())
		{
			*cfgHotkey = OrigHotkeyCombo;
			return;
		}
		else
			FinalHotkeyCombo = pInput->key_name_from_vk(HotkeyVK1);
	}

	#ifdef VERBOSE
	con.log("FinalHotkeyCombo = %s", FinalHotkeyCombo.c_str());
	#endif

	*cfgHotkey = FinalHotkeyCombo;
}

// If we don't run these in another thread, we end up locking the rendering
void ImGui_SetHotkeyComboThread(std::string* cfgHotkey)
{
	bWaitingForHotkey = true;

	ImGui_SetHotkey(cfgHotkey, true);

	bWaitingForHotkey = false;
	return;
}

void ImGui_SetHotkeyThread(std::string* cfgHotkey)
{
	bWaitingForHotkey = true;

	ImGui_SetHotkey(cfgHotkey, false);

	bWaitingForHotkey = false;
	return;
}

bool ImGui_ButtonSameLine(const char* label, bool samelinecheck, float offset,
	const ImVec2& size)
{
	bool ret = ImGui::Button(label, size);

	if (samelinecheck)
	{
		ImGuiStyle& style = ImGui::GetStyle();

		float window_visible_x2 = ImGui::GetCursorScreenPos().x + offset + ImGui::GetContentRegionAvail().x;
		float last_button_x2;
		float next_button_x2;

		last_button_x2 = ImGui::GetItemRectMax().x;
		next_button_x2 = last_button_x2 + style.ItemSpacing.x + size.x; // Expected position if next button was on same line
		if (next_button_x2 < window_visible_x2)
			ImGui::SameLine();
	}

	return ret;
}

bool ImGui_TabButton(const char* btnID, const char* text, const ImVec4& activeCol,
	const ImVec4& inactiveCol, MenuTab tabID, const char* icon, const ImColor& iconColor,
	const ImColor& textColor, const ImVec2& size)
{
	ImDrawList* drawList = ImGui::GetWindowDrawList();

	ImGui::PushStyleColor(ImGuiCol_Button, Tab == tabID ? activeCol : inactiveCol);
	bool ret = ImGui::Button(btnID, size);
	ImGui::PopStyleColor();

	auto p0 = ImGui::GetItemRectMin();
	auto p1 = ImGui::GetItemRectMax();

	float text_pos_x = (p1.x - p0.x) / 3;
	float icon_pos_x = text_pos_x / 2;

	float text_pos_y = (p1.y - p0.y) / 4;
	float icon_pos_y = (p1.y - p0.y) / 4;

	// 各语种长度差得远（日语「コントローラー」、韩语「게임패드」都容易顶到右边），
	// 这里按剩余宽度等比缩字号，最小缩到 0.72 倍，避免被裁掉半截。
	float fTextFontSize = ImGui::GetFontSize();
	{
		const float fAvailW = (p1.x - p0.x) - text_pos_x - 6.0f;
		const float fTextW = ImGui::CalcTextSize(text).x;
		if (fTextW > fAvailW && fTextW > 0.0f)
			fTextFontSize *= fmaxf(fAvailW / fTextW, 0.72f);
	}

	drawList->AddText(ImGui::GetFont(), ImGui::GetFontSize(), ImVec2(p0.x + icon_pos_x, p0.y + icon_pos_y), iconColor, icon, NULL, 0.0f, &ImVec4(p0.x, p0.y, p1.x, p1.y));
	drawList->AddText(ImGui::GetFont(), fTextFontSize, ImVec2(p0.x + text_pos_x, p0.y + text_pos_y), textColor, text, NULL, 0.0f, &ImVec4(p0.x, p0.y, p1.x, p1.y));
	// 伪粗：同一串再描一遍，右移不到一个像素，标签比正文明显更重
	drawList->AddText(ImGui::GetFont(), fTextFontSize, ImVec2(p0.x + text_pos_x + 0.7f, p0.y + text_pos_y), textColor, text, NULL, 0.0f, &ImVec4(p0.x, p0.y, p1.x, p1.y));

	if (ret)
	{
		Tab = tabID;
		OptionsFilter.Clear();
	}

	return ret;
}

bool ImGui_TrainerTabButton(const char* btnID, const char* text, const ImVec4& activeCol,
	const ImVec4& inactiveCol, TrainerTab tabID, const char* icon, const ImColor& iconColor,
	const ImColor& textColor, const ImVec2& size, const bool samelinecheck)
{
	ImDrawList* drawList = ImGui::GetWindowDrawList();

	ImGui::PushStyleColor(ImGuiCol_Button, CurTrainerTab == tabID ? activeCol : inactiveCol);
	bool ret = ImGui_ButtonSameLine(btnID, samelinecheck, 0.0f, size);
	ImGui::PopStyleColor();

	auto p0 = ImGui::GetItemRectMin();
	auto p1 = ImGui::GetItemRectMax();

	float textWidth = ImGui::CalcTextSize(text).x;
	float textHeight = ImGui::CalcTextSize(text).y;
	float iconWidth = ImGui::CalcTextSize(icon).x;

	float x_text_offset = (((p1.x - p0.x) - textWidth + iconWidth + 7.0f) * 0.5f);
	float y_text_offset = ((p1.y - p0.y) - textHeight) * 0.5f;

	float x_icon_offset = x_text_offset - iconWidth - 7.0f;
	float y_icon_offset = y_text_offset * 1.0f;

	// 同上：整体（图标+间距+文字）超宽时等比缩字
	float fTrainerFontSize = ImGui::GetFontSize();
	{
		const float fAvailW = (p1.x - p0.x) - 8.0f;
		const float fTotalW = textWidth + iconWidth + 7.0f;
		if (fTotalW > fAvailW && fTotalW > 0.0f)
			fTrainerFontSize *= fmaxf(fAvailW / fTotalW, 0.72f);
	}

	drawList->AddText(ImGui::GetFont(), fTrainerFontSize, ImVec2(p0.x + x_icon_offset, p0.y + y_icon_offset), iconColor, icon, NULL, 0.0f, &ImVec4(p0.x, p0.y, p1.x, p1.y));
	drawList->AddText(ImGui::GetFont(), fTrainerFontSize, ImVec2(p0.x + x_text_offset, p0.y + y_text_offset), textColor, text, NULL, 0.0f, &ImVec4(p0.x, p0.y, p1.x, p1.y));
	drawList->AddText(ImGui::GetFont(), fTrainerFontSize, ImVec2(p0.x + x_text_offset + 0.7f, p0.y + y_text_offset), textColor, text, NULL, 0.0f, &ImVec4(p0.x, p0.y, p1.x, p1.y));

	if (ret && tabID != TrainerTab::NumTabs)
		CurTrainerTab = tabID;

	return ret;
}

bool ImGui_BufferingBar(const char* label, float value, const ImVec2& size_arg, const ImU32& bg_col, const ImU32& fg_col) {
	ImGuiWindow* window = ImGui::GetCurrentWindow();
	if (window->SkipItems)
		return false;

	ImGuiContext& g = *GImGui;
	const ImGuiStyle& style = g.Style;
	const ImGuiID id = window->GetID(label);

	ImVec2 pos = window->DC.CursorPos;
	ImVec2 size = size_arg;
	size.x -= style.FramePadding.x * 2;

	const ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));
	ImGui::ItemSize(bb, style.FramePadding.y);
	if (!ImGui::ItemAdd(bb, id))
		return false;

	// Render
	const float circleStart = size.x * 0.7f;
	const float circleEnd = size.x;
	const float circleWidth = circleEnd - circleStart;

	window->DrawList->AddRectFilled(bb.Min, ImVec2(pos.x + circleStart, bb.Max.y), bg_col);
	window->DrawList->AddRectFilled(bb.Min, ImVec2(pos.x + circleStart * value, bb.Max.y), fg_col);

	const float t = (float)g.Time;
	const float r = size.y / 2;
	const float speed = 1.5f;

	const float a = speed * 0;
	const float b = speed * 0.333f;
	const float c = speed * 0.666f;

	const float o1 = (circleWidth + r) * (t + a - speed * (int)((t + a) / speed)) / speed;
	const float o2 = (circleWidth + r) * (t + b - speed * (int)((t + b) / speed)) / speed;
	const float o3 = (circleWidth + r) * (t + c - speed * (int)((t + c) / speed)) / speed;

	window->DrawList->AddCircleFilled(ImVec2(pos.x + circleEnd - o1, bb.Min.y + r), r, bg_col);
	window->DrawList->AddCircleFilled(ImVec2(pos.x + circleEnd - o2, bb.Min.y + r), r, bg_col);
	window->DrawList->AddCircleFilled(ImVec2(pos.x + circleEnd - o3, bb.Min.y + r), r, bg_col);

	return true;
}

bool ImGui_Spinner(const char* label, float radius, int thickness, const ImU32& color) {
	ImGuiWindow* window = ImGui::GetCurrentWindow();
	if (window->SkipItems)
		return false;

	ImGuiContext& g = *GImGui;
	const ImGuiStyle& style = g.Style;
	const ImGuiID id = window->GetID(label);

	ImVec2 pos = window->DC.CursorPos;
	ImVec2 size((radius) * 2, (radius + style.FramePadding.y) * 2);

	const ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));
	ImGui::ItemSize(bb, style.FramePadding.y);
	if (!ImGui::ItemAdd(bb, id))
		return false;

	// Render
	window->DrawList->PathClear();

	int num_segments = 30;
	int start = (int)abs(ImSin((float)g.Time * 1.8f) * (num_segments - 5));

	const float a_min = IM_PI * 2.0f * ((float)start) / (float)num_segments;
	const float a_max = IM_PI * 2.0f * ((float)num_segments - 3) / (float)num_segments;

	const ImVec2 centre = ImVec2(pos.x + radius, pos.y + radius + style.FramePadding.y);

	for (int i = 0; i < num_segments; i++) {
		const float a = a_min + ((float)i / (float)num_segments) * (a_max - a_min);
		window->DrawList->PathLineTo(ImVec2(centre.x + ImCos(a + (float)g.Time * 8) * radius,
			centre.y + ImSin(a + (float)g.Time * 8) * radius));
	}

	window->DrawList->PathStroke(color, false, (float)thickness);

	return true;
}
