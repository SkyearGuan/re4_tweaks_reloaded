#pragma once 
#include "Game.h"

enum class MenuTab
{
	Display,
	Interface,   // 菜单外观：背景/文字透明度、阴影、毛玻璃
	Audio,
	Mouse,
	Keyboard,
	Controller,
	Framerate,
	Gameplay,
	Misc,
	Memory,
	Hotkeys,
	Trainer,
	About,
	NumTabs,
};
extern MenuTab Tab;

enum class TrainerTab
{
	Patches,
	Overrides,
	Hotkeys,
	FlagEdit,
	EmMgr,
	ESP,
	DebugTools,
	ItemMgr,
	NumTabs
};
extern TrainerTab CurTrainerTab; // UI_Utility.cpp

bool ImGuiShouldAcceptInput(); // EndSceneHook.cpp

void ImGui_ItemSeparator();
void ImGui_ItemSeparator2();

struct ImGuiTextFilterCustom : public ImGuiTextFilter {
	IMGUI_API bool Draw2(const char* label = "Filter (inc,-exc)", float width = 0.0f); 
};

extern ImGuiTextFilterCustom OptionsFilter; // UI_Utility.cpp

// 说明文字统一颜色：比正文暗一档的灰。所有页面（含修改器）共用这一个值，
// 否则某一页忘了设就会突然冒出一片纯白，层级就断了。
ImVec4 ImGui_DescColor();
// 说明文字：比选项名淡一档的浅灰，保持可读的同时拉开层次
void ImGui_DescWrapped(const char* text);
// 说明性项目符号：符号和文字都用说明色，避免白色圆点配灰字
void ImGui_DescBulletText(const char* text);
// 搜索框右侧的清空按钮（×），宽高传 0 就用一行的标准高度。返回是否被点击。
bool ImGui_SearchClearButton(float width = 0.0f, float height = 0.0f, int nSlot = 0);

// 页面统一内容宽度。
// 按窗口宽度算（而不是「可用宽度 + 有没有滚动条」）时，宽度只跟面板尺寸有关，
// 同一页面每帧算出来完全一致，切页不会先画一帧错位置再纠正。
void ImGui_SetPageContentWidth(float width);
float ImGui_PageWidth();
// 进页面时调一次：按当前窗口宽度重算页面宽度
void ImGui_SyncPageContentWidth();
// 嵌套子窗口（如修改器页里再套一层的 BeginChild）用：
// 从父级页面宽度往下推，而不是看子窗口自己的滚动条状态，
// 否则外层滚动条消失/出现的那个瞬间，子窗口宽度会先变一帧再变回来。
void ImGui_SyncPageContentWidthForChild();
// 单元格内用：取「当前可用宽度」和「页面宽度」中较小的那个，
// 表格里仍然按单元格宽度换行，页面级则固定成同一宽度。
float ImGui_PageWidthAvail();

void ImGui_ColumnInit();
void ImGui_ColumnSwitch();
void ImGui_ColumnFinish();

void ImGui_BeginBackground();
void ImGui_EndBackground(float extraMargin = 10.0f, float rounding = 5.0f, bool fillX = true, ImColor bgCol = ImColor(25, 20, 20, 166));

void ImGui_SetHotkeyComboThread(std::string* cfgHotkey);
void ImGui_SetHotkeyThread(std::string* cfgHotkey);

bool ImGui_ButtonSameLine(const char* label, bool samelinecheck = true, 
	float offset = 0.0f, const ImVec2& size = ImVec2(0, 0));

bool ImGui_TabButton(const char* btnID, const char* text, const ImVec4& activeCol,
	const ImVec4& inactiveCol, MenuTab tabID, const char* icon, const ImColor& iconColor,
	const ImColor& textColor, const ImVec2& size = ImVec2(0, 0));
bool ImGui_TrainerTabButton(const char* btnID, const char* text, const ImVec4& activeCol,
	const ImVec4& inactiveCol, TrainerTab tabID, const char* icon, const ImColor& iconColor,
	const ImColor& textColor, const ImVec2& size = ImVec2(0, 0), const bool samelinecheck = true);

bool ImGui_BufferingBar(const char* label, float value, const ImVec2& size_arg, const ImU32& bg_col, const ImU32& fg_col);
bool ImGui_Spinner(const char* label, float radius, int thickness, const ImU32& color);
