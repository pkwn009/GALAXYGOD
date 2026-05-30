#pragma once
#include <Windows.h>
#include <sstream>

// ===== SCANNER INITIALIZATION =====
// Called on DLL attach to scan and initialize offsets

namespace ScannerInit
{
    // Global detected offsets
    static AutoDetect::DetectedOffsets g_DetectedOffsets = { 0 };
    static bool g_bScannedOffsets = false;
    
    // Initialize scanner
    void Initialize(DWORD hModule)
    {
        if (g_bScannedOffsets) return;
        
        printf("[SCANNER INIT] Starting auto offset detection...\n");
        
        g_DetectedOffsets = AutoDetect::DetectOffsets(hModule);
        g_bScannedOffsets = true;
        
        AutoDetect::PrintResults(g_DetectedOffsets);
        
        if (g_DetectedOffsets.bAllFound)
        {
            printf("[SCANNER INIT] ✓ All offsets detected successfully!\n");
        }
        else
        {
            printf("[SCANNER INIT] ⚠ Some offsets not found - using hardcoded fallback\n");
        }
    }
    
    // Get detected offset
    DWORD GetOffset(const char* szName)
    {
        if (strcmp(szName, "localPlayer") == 0) return g_DetectedOffsets.localPlayer_Offset;
        if (strcmp(szName, "health") == 0) return g_DetectedOffsets.health_Offset;
        if (strcmp(szName, "skeleton") == 0) return g_DetectedOffsets.skeleton_Offset;
        if (strcmp(szName, "yaw") == 0) return g_DetectedOffsets.yaw_Offset;
        if (strcmp(szName, "airswim") == 0) return g_DetectedOffsets.airswim_Offset;
        return 0;
    }
}
