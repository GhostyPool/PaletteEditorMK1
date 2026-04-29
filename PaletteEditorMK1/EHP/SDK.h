#pragma once
#define PLUGIN_API __declspec(dllexport)
#include "../ImGui/ImGui.h"

typedef __int64 MKCharacter;
typedef __int64 PlayerInfo;
typedef __int64 FGGameInfo;

enum PLAYER_NUM
{
	PLAYER1,
	PLAYER2,
	PLAYER3,
	PLAYER4,
	MAX_PLAYERS,
};

class MK12HOOKSDK {
public:
	static MKCharacter* (*GetCharacterObject)(PLAYER_NUM);
	static PlayerInfo* (*GetPlayerInfo)(PLAYER_NUM);
	static FGGameInfo* (*GetGameInfo)(void);
	static bool (*IsMenuActive)(void);
	static bool (*ImGui_Checkbox)(const char*, bool*);
	static void (*ImGui_SameLine)(float, float);
	static bool (*ImGui_IsKeyPressed)(int, int, unsigned int);
	static bool (*ImGui_IsItemHovered)(int);
	static void (*ImGui_SetTooltip)(const char*, ...);
	static float (*ImGui_CalcItemWidth)();
	static void (*ImGui_PopStyleColor)(int);
	static void (*ImGui_PushID)(const char*);
	static void (*ImGui_PopID)();
	static void (*ImGui_Text)(const char*);
	static bool (*ImGui_Button)(const char*);
	static bool (*ImGui_ButtonEx)(const char*, const ImVec2*, int);
	static bool (*ImGui_InputInt)(const char*, int*);
	static bool (*ImGui_InputFloat)(const char*, float*);
	static bool (*ImGui_InputText)(const char*, char*, size_t);
	static bool (*ImGui_BeginCombo)(const char*, const char*);
	static void (*ImGui_EndCombo)();
	static bool (*ImGui_Selectable)(const char*, bool);
	static void (*ImGui_SetItemDefaultFocus)();
	static void (*ImGui_Separator)();
	static bool (*ImGui_CollapsingHeader)(const char*);
	static bool (*ImGui_ColorEdit4)(const char*, float*);
	static uintptr_t(*GetPattern)(const char*, int);
	static int (*CreateHook)(void*, void*, void**);
	static void (*PushNotif)(int, const char*);
	static const char* (*GetVersion)();
	static void (*ImVector_ImGuiStyleMod_push_back)(void*, void*);
	static ImVec2* (*ImFont_CalcTextSizeA)(ImFont*, ImVec2*, float, float, float, const char*, const char*, const char**);
	static ImGuiContext** pGImGui;
	
	static void ImGui_PushStyleColor(int idx, const ImVec4& col);
	static const ImVec4& ImGui_GetStyleColorVec4(int idx);
	static ImGuiStyle& ImGui_GetStyle();
	static ImGuiIO& ImGui_GetIO();
	static bool ImGui_IsItemActive();
	static bool ImGui_IsItemDeactivatedAfterEdit();
	static ImVec2 ImGui_GetCursorPos();
	static ImVec2 ImGui_GetItemRectSize();
	static ImVec2 ImGui_CalcTextSize(const char* text, const char* text_end = NULL, bool hide_text_after_double_hash = false, float wrap_width = -1.0f);

	static bool ms_bIsInitialized;
	static void Initialize();
	static bool IsOK();
};