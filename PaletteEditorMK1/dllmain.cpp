// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include "PaletteEditor/PaletteEditor.h"
#include "plugin/Settings.h"
#include "minhook/include/minhook.h"
#include "EHP/SDK.h"

extern "C" PLUGIN_API const char* GetPluginName()
{
    return "PaletteEditorMK1";
}

extern "C" PLUGIN_API const char* GetPluginProject()
{
    return "MK12HOOK";
}

extern "C" PLUGIN_API const char* GetPluginTabName()
{
    return "Palette Editor";
}

static bool ValidateGameVersion();
extern "C" __declspec(dllexport) void OnInitialize()
{
    MH_Initialize();
    eLog::Initialize();
    PatternSolver::Initialize();

    if (!ValidateGameVersion())
        return;

    MK12HOOKSDK::Initialize();
    if (!MK12HOOKSDK::IsOK())
    {
        LOG_ERROR("Could not start as EHP plugin!");
        return;
    }

    if (SettingsMgr.bEnableConsoleWindow)
    {
        AllocConsole();
        freopen("CONOUT$", "w", stdout);
        freopen("CONOUT$", "w", stderr);
    }

    eLog::Message(ELogLevel::Info, "%s (%s | %s) Begin!", PROJ_NAME, VERSION, __DATE__);

    PaletteEditor::GetPalettesFolderPath();

    Trampoline* tramp = Trampoline::MakeTrampoline(GetModuleHandle(nullptr));
    Memory::VP::ReadCall(_pattern(PATID_SetPaletteTexture), PaletteEditor::oSetTextureParameterValue);
    Memory::VP::InjectHook(_pattern(PATID_SetPaletteTexture), tramp->Jump(PaletteEditor::SetPaletteTexture_Hook));
}

static bool ValidateGameVersion()
{
    if (PatternSolver::CheckMissingPatterns())
    {
        int result = MessageBoxW(nullptr,
            L"Could not start " PROJ_NAMEW "!\n\n"
            L"One or more code patterns could not be found. This might indicate the game version is not supported or the plugin has not been updated yet.\n\n"
            L"You might experience bugs or crashes.\n"
            L"Launch anyway?\n",
            PROJ_NAMEW,
            MB_ICONWARNING | MB_YESNO | MB_SYSTEMMODAL);

        if (result == IDYES)
            return true;
        else
            ExitProcess(1);
    }
    return true;
}

extern "C" PLUGIN_API void OnShutdown()
{
}

// Called every game tick
extern "C" PLUGIN_API void OnFrameTick()
{
    PaletteEditor::Tick::CheckPalettes();
    PaletteEditor::Tick::ProcessTickQueue();
}

// Called on match/fight start
extern "C" PLUGIN_API void OnFightStartup()
{
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

