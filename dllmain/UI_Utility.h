#pragma once 
#include "Game.h"

enum class MenuTab
{
	Display,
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

// 说明文字：比选项名淡一档的浅灰，保持可读的同时拉开层次
void ImGui_DescWrapped(const char* text);

// 页面统一内容宽度。
// ImGui 的可用宽度在有滚动条时会少掉一条滚动条的宽度，
// 导致「一页放得下」的标签和「要滚动」的标签左右排版不一样，切页时内容会左右跳。
// 这里统一按「永远预留一条滚动条」来算宽度，各页共用同一个值。
void ImGui_SetPageContentWidth(float width);
float ImGui_PageWidth();
// 按当前窗口（含嵌套的 BeginChild）重新算一次页面宽度，进页面时调一次即可
void ImGui_SyncPageContentWidth();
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
