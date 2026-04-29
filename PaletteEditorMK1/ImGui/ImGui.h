#pragma once
#include "../utils/utils.h"

#define ImGuiCol_Button 21
#define ImGuiCol_ButtonHovered 22
#define ImGuiCol_ButtonActive 23

#define ImGuiKey_Enter 525
#define ImGuiKey_KeypadEnter 627
#define ImGuiKey_Space 524

struct ImVec2
{
	float x, y;
};

struct ImVec4
{
	float x, y, z, w;
};

struct ImGuiColorMod
{
	int				Col;
	ImVec4          BackupValue;
};

struct ImGuiIO
{
	char pad[0xAA];
	bool WantTextInput;
	char _pad[0x3835];
};
VALIDATE_SIZE(ImGuiIO, 0x38E0);

struct ImGuiStyle
{
	char pad2[0x3C];
	ImVec2 FramePadding;
	float FrameRounding;
	float FrameBorderSize;
	ImVec2 ItemSpacing;
	char _pad[0x9C];
	ImVec4 Colors[56];
	char __pad[0x14];
};
VALIDATE_OFFSET(ImGuiStyle, Colors, 0xF0);
VALIDATE_SIZE(ImGuiStyle, 0x484);

struct ImVector
{
	int Size;
	int Capacity;
	void* Data;
};

struct ImRect
{
	ImVec2 Min;
	ImVec2 Max;

	ImVec2 GetSize() const { return ImVec2{ Max.x - Min.x, Max.y - Min.y }; }
};

struct ImGuiLastItemData
{
	unsigned int ID;
	int InFlags;
	int StatusFlags;
	ImRect Rect;
	char pad[0x34];
};

struct ImGuiWindowTempData
{
	ImVec2 CursorPos;
};

struct ImGuiWindow
{
	char pad1[0x28];
	ImVec2 Pos;
	char pad2[0x68];
	ImVec2 Scroll;
	char pad3[0x78];
	ImGuiWindowTempData DC;
};
VALIDATE_OFFSET(ImGuiWindow, Pos, 0x28);
VALIDATE_OFFSET(ImGuiWindow, Scroll, 0x98);
VALIDATE_OFFSET(ImGuiWindow, DC, 0x118);

struct ImFont
{
	char pad1[0x14];
	float FontSize;
};

struct ImGuiContext
{
	char pad[8];
	ImGuiIO IO;
	char pad1[0x40];
	ImGuiStyle Style;
	char pad9[0x4];
	ImFont* Font;
	float FontSize;
	char pad2[0x2E4];
	ImGuiWindow* CurrentWindow;
	char pad3[0x6C];
	unsigned int ActiveId;
	char pad4[0xC];
	bool ActiveIdHasBeenEditedBefore;
	char pad5[0x1F];
	unsigned int ActiveIdPreviousFrame;
	bool ActiveIdPreviousFrameIsAlive;
	bool ActiveIdPreviousFrameHasBeenEditedBefore;
	char pad6[0x926];
	ImGuiLastItemData LastItemData;
	char pad7[0x74];
	int DebugFlashStyleColorIdx;
	ImVector ColorStack;
	char pad8[0xAD0];
};
VALIDATE_OFFSET(ImGuiContext, Style, 0x3928);
VALIDATE_OFFSET(ImGuiContext, Font, 0x3DB0);
VALIDATE_OFFSET(ImGuiContext, CurrentWindow, 0x40A0);
VALIDATE_OFFSET(ImGuiContext, ActiveId, 0x4114);
VALIDATE_OFFSET(ImGuiContext, ActiveIdHasBeenEditedBefore, 0x4124);
VALIDATE_OFFSET(ImGuiContext, ActiveIdPreviousFrame, 0x4144);
VALIDATE_OFFSET(ImGuiContext, LastItemData, 0x4A70);
VALIDATE_OFFSET(ImGuiContext, DebugFlashStyleColorIdx, 0x4B34);
VALIDATE_SIZE(ImGuiContext, 0x5618);