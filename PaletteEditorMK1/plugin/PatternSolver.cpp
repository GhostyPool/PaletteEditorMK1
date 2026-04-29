#include "pch.h"
#include "PatternSolver.h"
#include <chrono>

uintptr_t PatternSolver::ms_patterns[PATID_Total_Patterns];


uintptr_t PatternSolver::GetPattern(const char* szPattern, int offset)
{
    uintptr_t addr = 0;
    try {
        addr = (uintptr_t)hook::txn::get_pattern(szPattern, offset);
    }
    TXN_CATCH();

    return addr;
}

uintptr_t PatternSolver::GetPatternFromHook(const char* szPattern, int offset)
{
    static const auto segments = hook::txn::get_all_readable_sections(GetModuleHandleW(L"mk1hook.asi"));
    uintptr_t addr = 0;
    try {
        addr = (uintptr_t)hook::txn::get_pattern(segments, szPattern, offset);
    }
    TXN_CATCH();

    return addr;
}

void PatternSolver::Initialize()
{
    eLog::Message(ELogLevel::Info, "Starting pattern search");

    for (int i = 0; i < PATID_Total_Patterns; i++)
        ms_patterns[i] = 0;

    auto begin = std::chrono::high_resolution_clock::now();

    ms_patterns[PATID_FName_ctor_char] = GetPattern("48 89 5C 24 ? 57 48 83 EC ? 48 89 54 24 ? 41 8B F8", 0);
    ms_patterns[PATID_FName_ctor_wchar] = GetPattern("48 89 5C 24 ? 57 48 83 EC ? 48 8B D9 48 89 54 24 ? 33 C9", 0);
    ms_patterns[PATID_FName_ToString] = GetPattern("48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? ? ? 48 8B F1 8B F8", 0);

    ms_patterns[PATID_FMemory_QuantizeSize] = GetPattern("4C 8B 0D ? ? ? ? 4D 85 C9 75 ? 48 8B C1", 0);
    ms_patterns[PATID_FMemory_Realloc] = GetPattern("48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B F1 41 8B D8 48 8B 0D", 0);
    ms_patterns[PATID_FMemory_Free] = GetPattern("48 85 C9 74 ? 53 48 83 EC ? 48 8B D9 48 8B 0D", 0);

    ms_patterns[PATID_BulkData_Lock] = GetPattern("48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 8B 41 ? 8B FA", 0);
    ms_patterns[PATID_BulkData_Unlock] = GetPattern("8B 41 ? 48 8B D1 C1 E8 ? C6 41", 0);
    ms_patterns[PATID_BulkData_Realloc] = GetPattern("48 89 5C 24 ? 57 48 83 EC ? 48 8B F9 45 33 C0 48 8B 49 ? 48 8B DA", 0);

    ms_patterns[PATID_FWeakObjectPtr_Get] = GetPattern("44 8B 41 ? 45 85 C0 74 ? ? ? 85 C9 78 ? 3B 0D ? ? ? ? 7D ? 8B C1 99 0F B7 D2 03 C2 C1 F8 ? 4C 63 C8 81 E1 ? ? ? ? 7D ? FF C9 81 C9 ? ? ? ? FF C1 48 63 C1 ? ? ? ? 48 8B 05 ? ? ? ? ? ? ? ? ? ? ? ? 48 85 C0 74 ? 44 39 40 ? 75 ? F7 40 ? ? ? ? ? 75 ? ? ? ? C3", 0);
    ms_patterns[PATID_FWeakObjectPtr_Equal] = GetPattern("40 53 48 83 EC ? 48 8B D9 48 85 D2 74 ? 8B 52 ? ? ? 48 8D 0D", 0);
    ms_patterns[PATID_FWeakObjectPtr_IsValid] = GetPattern("44 8B 41 ? 45 85 C0 74 ? ? ? 85 C9 78 ? 3B 0D ? ? ? ? 7D ? 8B C1 99 0F B7 D2 03 C2 C1 F8 ? 4C 63 C8 81 E1 ? ? ? ? 7D ? FF C9 81 C9 ? ? ? ? FF C1 48 63 C1 ? ? ? ? 48 8B 05 ? ? ? ? ? ? ? ? ? ? ? ? 48 85 C0 74 ? 44 39 40 ? 75 ? F7 40 ? ? ? ? ? 75 ? B0", 0);

    ms_patterns[PATID_UTexture2D_UpdateResource] = GetPattern("40 53 48 83 EC ? 45 33 C0 33 D2 48 8B D9 E8 ? ? ? ? 33 C9", 0);

    ms_patterns[PATID_SetPaletteTexture] = GetPattern("E8 ? ? ? ? 48 8B 4C 24 ? 48 8B 7C 24 ? 48 8B 74 24 ? 48 8B 6C 24 ? 48 8B 9C 24", 0);

    auto end = std::chrono::high_resolution_clock::now();

    auto time = std::chrono::duration_cast<std::chrono::milliseconds>(end - begin);
    auto timeSeconds = std::chrono::duration_cast<std::chrono::seconds>(end - begin);
    eLog::Message(ELogLevel::Info, "Checked %d patterns in %dms (%ds)", PATID_Total_Patterns, time.count(), timeSeconds.count());
}

int PatternSolver::GetNumPatternsOK()
{
    int patternNum = 0;

    for (int i = 0; i < PATID_Total_Patterns; i++)
        if (ms_patterns[i]) patternNum++;
    return patternNum;
}

bool PatternSolver::CheckMissingPatterns()
{
    int missingPatterns = 0;
    for (int i = 0; i < PATID_Total_Patterns; i++)
        if (ms_patterns[i] == 0)
        {
            missingPatterns++;
            eLog::Message(ELogLevel::Error, "Could not find %s!", GetPatternName(i));
        }
    return missingPatterns > 0;
}

const char* PatternSolver::GetPatternName(int id)
{
    if (id >= PATID_Total_Patterns)
        return "UNKNOWN";

    static const char* szPatternNames[PATID_Total_Patterns] = {
        "FName_ctor_char",
        "FName_ctor_wchar",
        "FName_ToString",
        "FMemory_QuantizeSize",
        "FMemory_Realloc",
        "FMemory_Free",
        "BulkData_Lock",
        "BulkData_Unlock",
        "BulkData_Realloc",
        "FWeakObjectPtr_Get",
        "FWeakObjectPtr_Equal",
        "FWeakObjectPtr_IsValid",
        "UTexture2D_UpdateResource",
        "SetPaletteTexture"
    };   

    return szPatternNames[id];
}

uintptr_t _pattern(EPatternID id)
{
    if (id >= PATID_Total_Patterns)
        return 0;

    return PatternSolver::ms_patterns[id];
}
