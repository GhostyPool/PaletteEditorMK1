#include "pch.h"
#include "SDK.h"

bool MK12HOOKSDK::ms_bIsInitialized = false;
bool (*MK12HOOKSDK::IsMenuActive)(void) = nullptr;
MKCharacter* (*MK12HOOKSDK::GetCharacterObject)(PLAYER_NUM) = nullptr;
PlayerInfo* (*MK12HOOKSDK::GetPlayerInfo)(PLAYER_NUM) = nullptr;
FGGameInfo* (*MK12HOOKSDK::GetGameInfo)(void) = nullptr;

bool (*MK12HOOKSDK::ImGui_Checkbox)(const char*, bool*) = nullptr;
void (*MK12HOOKSDK::ImGui_SameLine)(float, float) = nullptr;
bool (*MK12HOOKSDK::ImGui_IsKeyPressed)(int, int, unsigned int) = nullptr;
bool (*MK12HOOKSDK::ImGui_IsItemHovered)(int) = nullptr;
void (*MK12HOOKSDK::ImGui_SetTooltip)(const char*, ...) = nullptr;
float (*MK12HOOKSDK::ImGui_CalcItemWidth)() = nullptr;
void (*MK12HOOKSDK::ImGui_PopStyleColor)(int) = nullptr;
void (*MK12HOOKSDK::ImGui_PushID)(const char*) = nullptr;
void (*MK12HOOKSDK::ImGui_PopID)() = nullptr;
void (*MK12HOOKSDK::ImGui_Text)(const char*) = nullptr;
bool (*MK12HOOKSDK::ImGui_Button)(const char*) = nullptr;
bool (*MK12HOOKSDK::ImGui_ButtonEx)(const char*, const ImVec2*, int) = nullptr;
bool (*MK12HOOKSDK::ImGui_InputInt)(const char*, int*) = nullptr;
bool (*MK12HOOKSDK::ImGui_InputFloat)(const char*, float*) = nullptr;
bool (*MK12HOOKSDK::ImGui_InputText)(const char*, char*, size_t) = nullptr;
bool (*MK12HOOKSDK::ImGui_BeginCombo)(const char*, const char*) = nullptr;
void (*MK12HOOKSDK::ImGui_EndCombo)() = nullptr;
bool (*MK12HOOKSDK::ImGui_Selectable)(const char*, bool) = nullptr;
void (*MK12HOOKSDK::ImGui_SetItemDefaultFocus)() = nullptr;
void (*MK12HOOKSDK::ImGui_Separator)() = nullptr;
bool (*MK12HOOKSDK::ImGui_CollapsingHeader)(const char*) = nullptr;
bool (*MK12HOOKSDK::ImGui_ColorEdit4)(const char*, float*) = nullptr;
uintptr_t(*MK12HOOKSDK::GetPattern)(const char*, int) = nullptr;
int (*MK12HOOKSDK::CreateHook)(void*, void*, void**) = nullptr;
void (*MK12HOOKSDK::PushNotif)(int, const char*) = nullptr;
const char* (*MK12HOOKSDK::GetVersion)() = nullptr;
void (*MK12HOOKSDK::ImVector_ImGuiStyleMod_push_back)(void*, void*) = nullptr;
ImVec2* (*MK12HOOKSDK::ImFont_CalcTextSizeA)(ImFont*, ImVec2*, float, float, float, const char*, const char*, const char**) = nullptr;
ImGuiContext** MK12HOOKSDK::pGImGui = nullptr;

void MK12HOOKSDK::ImGui_PushStyleColor(int idx, const ImVec4& col)
{
	ImGuiContext*& GImGui = *pGImGui;

	ImGuiColorMod backup;
	backup.Col = idx;
	backup.BackupValue = GImGui->Style.Colors[idx];
	ImVector_ImGuiStyleMod_push_back(&GImGui->ColorStack, &backup);
	if (GImGui->DebugFlashStyleColorIdx != idx)
		GImGui->Style.Colors[idx] = col;
}

const ImVec4& MK12HOOKSDK::ImGui_GetStyleColorVec4(int idx)
{
	ImGuiContext*& GImGui = *pGImGui;
	return GImGui->Style.Colors[idx];
}

ImGuiStyle& MK12HOOKSDK::ImGui_GetStyle()
{
	ImGuiContext*& GImGui = *pGImGui;
	return GImGui->Style;
}

ImGuiIO& MK12HOOKSDK::ImGui_GetIO()
{
	ImGuiContext*& GImGui = *pGImGui;
	return GImGui->IO;
}

bool MK12HOOKSDK::ImGui_IsItemActive()
{
	ImGuiContext*& GImGui = *pGImGui;
	if (GImGui->ActiveId)
		return GImGui->ActiveId == GImGui->LastItemData.ID;
	return false;
}

bool MK12HOOKSDK::ImGui_IsItemDeactivatedAfterEdit()
{
	ImGuiContext*& GImGui = *pGImGui;
	bool isItemDeactivated = false;

	if (GImGui->LastItemData.StatusFlags & 32)
		isItemDeactivated = (GImGui->LastItemData.StatusFlags & 64) != 0;
	else
		isItemDeactivated = GImGui->ActiveIdPreviousFrame == GImGui->LastItemData.ID && GImGui->ActiveIdPreviousFrame != 0 && GImGui->ActiveId != GImGui->LastItemData.ID;

	return isItemDeactivated && (GImGui->ActiveIdPreviousFrameHasBeenEditedBefore || (GImGui->ActiveId == 0 && GImGui->ActiveIdHasBeenEditedBefore));
}

ImVec2 MK12HOOKSDK::ImGui_GetCursorPos()
{
	ImGuiContext*& GImGui = *pGImGui;
	ImGuiWindow* window = GImGui->CurrentWindow;
	return ImVec2{ window->DC.CursorPos.x - window->Pos.x + window->Scroll.x, window->DC.CursorPos.y - window->Pos.y + window->Scroll.y };
}

ImVec2 MK12HOOKSDK::ImGui_GetItemRectSize()
{
	ImGuiContext*& GImGui = *pGImGui;
	return GImGui->LastItemData.Rect.GetSize();
}

static const char* FindRenderedTextEnd(const char* text, const char* text_end)
{
	const char* text_display_end = text;
	if (!text_end)
		text_end = (const char*)-1;

	while (text_display_end < text_end && *text_display_end != '\0' && (text_display_end[0] != '#' || text_display_end[1] != '#'))
		text_display_end++;
	return text_display_end;
}

ImVec2 MK12HOOKSDK::ImGui_CalcTextSize(const char* text, const char* text_end, bool hide_text_after_double_hash, float wrap_width)
{
	ImGuiContext*& GImGui = *pGImGui;

	const char* text_display_end;
	if (hide_text_after_double_hash)
		text_display_end = FindRenderedTextEnd(text, text_end);
	else
		text_display_end = text_end;

	ImFont* font = GImGui->Font;
	const float font_size = GImGui->FontSize;
	if (text == text_display_end)
		return ImVec2(0.0f, font_size);
	ImVec2 text_size{};
	ImFont_CalcTextSizeA(font, &text_size, font_size, FLT_MAX, wrap_width, text, text_display_end, NULL);

	text_size.x = ((float)(int)(text_size.x + 0.99999f));

	return text_size;
}

void MK12HOOKSDK::Initialize()
{
	HMODULE hook = GetModuleHandleW(L"mk1hook.asi");
	if (!hook)
		return;

	IsMenuActive = (bool(*)())GetProcAddress(hook, "MK12HOOK_GetMenuActive");
	if (!IsMenuActive)
		return;

	GetCharacterObject = (MKCharacter*(*)(PLAYER_NUM))GetProcAddress(hook, "MK12HOOK_GetCharacterObject");
	if (!GetCharacterObject)
		return;

	GetPlayerInfo = (PlayerInfo*(*)(PLAYER_NUM))GetProcAddress(hook, "MK12HOOK_GetPlayerInfo");
	if (!GetPlayerInfo)
		return;

	GetGameInfo = (FGGameInfo*(*)())GetProcAddress(hook, "MK12HOOK_GetGameInfo");
	if (!GetGameInfo)
		return;

	ImGui_Checkbox = (bool(*)(const char*, bool*))GetProcAddress(hook, "MK12HOOK_ImGui_Checkbox");
	if (!ImGui_Checkbox)
		return;

	ImGui_SameLine = (void(*)(float, float))PatternSolver::GetPatternFromHook("48 8B 05 ? ? ? ? 0F 28 D8", 0);
	if (!ImGui_SameLine)
		return;

	uintptr_t IsKeyPressedpat = PatternSolver::GetPatternFromHook("E8 ? ? ? ? 84 C0 74 ? 45 88 B7 ? ? ? ? 41 8B BF", 0);
	ImGui_IsKeyPressed = (bool(*)(int, int, unsigned int))(IsKeyPressedpat + 5 + *(int*)(IsKeyPressedpat + 1));
	if (!ImGui_IsKeyPressed)
		return;

	ImGui_IsItemHovered = (bool(*)(int))PatternSolver::GetPatternFromHook("48 89 5C 24 ? 4C 8B 0D", 0);
	if (!ImGui_IsItemHovered)
		return;

	ImGui_SetTooltip = (void(*)(const char*, ...))PatternSolver::GetPatternFromHook("48 89 4C 24 ? 48 89 54 24 ? 4C 89 44 24 ? 4C 89 4C 24 ? 53 57 48 83 EC ? 48 8B D9", 0);
	if (!ImGui_SetTooltip)
		return;

	ImGui_CalcItemWidth = (float(*)())PatternSolver::GetPatternFromHook("48 8B 0D ? ? ? ? F6 81", 0);
	if (!ImGui_CalcItemWidth)
		return;

	ImGui_PopStyleColor = (void(*)(int))PatternSolver::GetPatternFromHook("40 53 48 83 EC ? 48 8B 1D ? ? ? ? 44 8B C1 8B 83", 0);
	if (!ImGui_PopStyleColor)
		return;

	ImGui_PushID = (void(*)(const char*))PatternSolver::GetPatternFromHook("48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B 05 ? ? ? ? 33 D2", 0);
	if (!ImGui_PushID)
		return;

	ImGui_PopID = (void(*)())PatternSolver::GetPatternFromHook("48 8B 05 ? ? ? ? 48 8B 88 ? ? ? ? 8B 81 ? ? ? ? 83 F8 ? 7F ? 48 8D 0D ? ? ? ? E9", 0);
	if (!ImGui_PopID)
		return;

	uintptr_t GImGuipat = PatternSolver::GetPatternFromHook("48 8B 1D ? ? ? ? B9 ? ? ? ? FF 15", 0);
	pGImGui = reinterpret_cast<ImGuiContext**>(GImGuipat + 7 + *(int*)(GImGuipat + 3));

	uintptr_t ImVector_ImGuiStyleMod_push_backpat = PatternSolver::GetPatternFromHook("E8 ? ? ? ? 83 BB ? ? ? ? ? 74 ? 0F 10 83 ? ? ? ? 0F 11 83 ? ? ? ? F3 0F 10 8B", 0);
	ImVector_ImGuiStyleMod_push_back = (void(*)(void*, void*))(ImVector_ImGuiStyleMod_push_backpat + 5 + *(int*)(ImVector_ImGuiStyleMod_push_backpat + 1));
	if (!ImVector_ImGuiStyleMod_push_back)
		return;

	ImFont_CalcTextSizeA = (ImVec2*(*)(ImFont*, ImVec2*, float, float, float, const char*, const char*, const char**))PatternSolver::GetPatternFromHook("48 8B C4 53 ? 48 81 EC", 0);
	if (!ImFont_CalcTextSizeA)
		return;

	ImGui_Text = (void(*)(const char*))GetProcAddress(hook, "MK12HOOK_ImGui_Text");
	if (!ImGui_Text)
		return;

	ImGui_Button = (bool(*)(const char*))GetProcAddress(hook, "MK12HOOK_ImGui_Button");
	if (!ImGui_Button)
		return;

	ImGui_ButtonEx = (bool(*)(const char*, const ImVec2*, int))PatternSolver::GetPatternFromHook("4C 8B DC 49 89 5B ? 55 56 57 41 54 41 55 41 56 41 57 49 8D 6B ? 48 81 EC ? ? ? ? 48 8B 05", 0);
	if (!ImGui_ButtonEx)
		return;

	ImGui_InputInt = (bool(*)(const char*, int*))GetProcAddress(hook, "MK12HOOK_ImGui_InputInt");
	if (!ImGui_InputInt)
		return;

	ImGui_InputFloat = (bool(*)(const char*, float*))GetProcAddress(hook, "MK12HOOK_ImGui_InputFloat");
	if (!ImGui_InputFloat)
		return;

	ImGui_InputText = (bool(*)(const char*, char*, size_t))GetProcAddress(hook, "MK12HOOK_ImGui_InputText");
	if (!ImGui_InputText)
		return;

	ImGui_BeginCombo = (bool(*)(const char*, const char*))GetProcAddress(hook, "MK12HOOK_ImGui_BeginCombo");
	if (!ImGui_BeginCombo)
		return;

	ImGui_EndCombo = (void(*)())GetProcAddress(hook, "MK12HOOK_ImGui_EndCombo");
	if (!ImGui_EndCombo)
		return;

	ImGui_Selectable = (bool(*)(const char*, bool))GetProcAddress(hook, "MK12HOOK_ImGui_Selectable");
	if (!ImGui_Selectable)
		return;

	ImGui_SetItemDefaultFocus = (void(*)())GetProcAddress(hook, "MK12HOOK_ImGui_SetItemDefaultFocus");
	if (!ImGui_SetItemDefaultFocus)
		return;

	ImGui_Separator = (void(*)())GetProcAddress(hook, "MK12HOOK_ImGui_Separator");
	if (!ImGui_Separator)
		return;

	ImGui_CollapsingHeader = (bool(*)(const char*))GetProcAddress(hook, "MK12HOOK_ImGui_CollapsingHeader");
	if (!ImGui_CollapsingHeader)
		return;

	ImGui_ColorEdit4 = (bool(*)(const char*, float*))GetProcAddress(hook, "MK12HOOK_ImGui_ColorEdit4");
	if (!ImGui_ColorEdit4)
		return;

	GetPattern = (uintptr_t(*)(const char*, int))GetProcAddress(hook, "MK12HOOK_GetPattern");
	if (!GetPattern)
		return;

	CreateHook = (int(*)(LPVOID, LPVOID, LPVOID*))GetProcAddress(hook, "MK12HOOK_CreateHook");
	if (!CreateHook)
		return;

	PushNotif = (void(*)(int, const char*))GetProcAddress(hook, "MK12HOOK_PushNotif");
	if (!PushNotif)
		return;

	GetVersion = (const char*(*)())GetProcAddress(hook, "MK12HOOK_GetVersion");
	if (!GetVersion)
		return;

	ms_bIsInitialized = true;
}

bool MK12HOOKSDK::IsOK()
{
	return ms_bIsInitialized;
}
