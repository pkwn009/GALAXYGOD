#pragma once
#include <Windows.h>
#include <vector>
#include <cstring>
#include <fstream>

// ===== AUTO OFFSET SCANNER FOR GALAXYGOD X2 =====
// Pattern Scanning & Dynamic Offset Detection
// Supports XOR'd pointers and multi-level dereferencing

namespace OffsetScanner
{
    // ========== SIGNATURE PATTERNS ==========
    
    // Pattern for localPlayer pointer
    const BYTE localPlayer_SIG[] = {
        0x8B, 0x91, 0x30, 0x01, 0x0D, 0x00
    };
    const char localPlayer_MASK[] = "xxxxxx";
    
    // Pattern for Health offset (0x04B4)
    const BYTE health_SIG[] = {
        0xF3, 0x0F, 0x10, 0x83, 0xB4, 0x04, 0x00, 0x00
    };
    const char health_MASK[] = "xxxxxxxx";
    
    // Pattern for GetSkeleton (0x1224)
    const BYTE skeleton_SIG[] = {
        0x8B, 0x91, 0x24, 0x12, 0x00, 0x00
    };
    const char skeleton_MASK[] = "xxxxxx";
    
    // Pattern for YAW angle (0x13C4)
    const BYTE yaw_SIG[] = {
        0xF3, 0x0F, 0x11, 0x83, 0xC4, 0x13, 0x00, 0x00
    };
    const char yaw_MASK[] = "xxxxxxxx";
    
    // Pattern for AirSwim flag (0x1374)
    const BYTE airswim_SIG[] = {
        0xC7, 0x87, 0x74, 0x13, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00
    };
    const char airswim_MASK[] = "xxxxxxxxxx";
    
    // ========== SCANNER FUNCTIONS ==========
    
    inline bool ComparePattern(const BYTE* pAddress, const BYTE* pPattern, const char* pMask)
    {
        for (; *pMask; ++pPattern, ++pMask, ++pAddress)
        {
            if (*pMask == 'x' && *pAddress != *pPattern)
                return false;
        }
        return true;
    }
    
    DWORD FindPattern(DWORD dwAddress, DWORD dwSize, BYTE* bMask, char* szMask)
    {
        for (DWORD i = 0; i < dwSize; i++)
        {
            if (ComparePattern((BYTE*)(dwAddress + i), bMask, szMask))
            {
                return (DWORD)(dwAddress + i);
            }
        }
        return 0;
    }
    
    DWORD ExtractOffset(DWORD dwAddress, int nInstructionSize = 6)
    {
        DWORD offset = *(DWORD*)(dwAddress + 2);
        return offset & 0xFFFFFF;
    }
    
    DWORD ExtractXORKey(DWORD dwAddress)
    {
        for (int i = 0; i < 16; i++)
        {
            BYTE* pByte = (BYTE*)(dwAddress + i);
            if (*pByte == 0x35)
            {
                return *(DWORD*)(dwAddress + i + 1);
            }
        }
        return 0;
    }
    
    struct OffsetResult
    {
        DWORD offset;
        DWORD xorKey;
        bool bValid;
        const char* szName;
    };
    
    OffsetResult ScanLocalPlayer(DWORD hModule)
    {
        OffsetResult result = { 0, 0, false, "localPlayer" };
        
        MODULEINFO modInfo = { 0 };
        GetModuleInformation(GetCurrentProcess(), (HMODULE)hModule, &modInfo, sizeof(MODULEINFO));
        
        DWORD dwFound = FindPattern(
            (DWORD)modInfo.lpBaseOfDll,
            modInfo.SizeOfImage,
            (BYTE*)localPlayer_SIG,
            (char*)localPlayer_MASK
        );
        
        if (dwFound)
        {
            result.offset = ExtractOffset(dwFound);
            result.xorKey = ExtractXORKey(dwFound);
            result.bValid = true;
        }
        
        return result;
    }
    
    OffsetResult ScanHealth(DWORD hModule)
    {
        OffsetResult result = { 0, 0, false, "Health" };
        
        MODULEINFO modInfo = { 0 };
        GetModuleInformation(GetCurrentProcess(), (HMODULE)hModule, &modInfo, sizeof(MODULEINFO));
        
        DWORD dwFound = FindPattern(
            (DWORD)modInfo.lpBaseOfDll,
            modInfo.SizeOfImage,
            (BYTE*)health_SIG,
            (char*)health_MASK
        );
        
        if (dwFound)
        {
            result.offset = ExtractOffset(dwFound);
            result.bValid = true;
        }
        
        return result;
    }
    
    OffsetResult ScanSkeleton(DWORD hModule)
    {
        OffsetResult result = { 0, 0, false, "Skeleton" };
        
        MODULEINFO modInfo = { 0 };
        GetModuleInformation(GetCurrentProcess(), (HMODULE)hModule, &modInfo, sizeof(MODULEINFO));
        
        DWORD dwFound = FindPattern(
            (DWORD)modInfo.lpBaseOfDll,
            modInfo.SizeOfImage,
            (BYTE*)skeleton_SIG,
            (char*)skeleton_MASK
        );
        
        if (dwFound)
        {
            result.offset = ExtractOffset(dwFound);
            result.bValid = true;
        }
        
        return result;
    }
    
    OffsetResult ScanYAW(DWORD hModule)
    {
        OffsetResult result = { 0, 0, false, "YAW" };
        
        MODULEINFO modInfo = { 0 };
        GetModuleInformation(GetCurrentProcess(), (HMODULE)hModule, &modInfo, sizeof(MODULEINFO));
        
        DWORD dwFound = FindPattern(
            (DWORD)modInfo.lpBaseOfDll,
            modInfo.SizeOfImage,
            (BYTE*)yaw_SIG,
            (char*)yaw_MASK
        );
        
        if (dwFound)
        {
            result.offset = ExtractOffset(dwFound);
            result.bValid = true;
        }
        
        return result;
    }
    
    OffsetResult ScanAirSwim(DWORD hModule)
    {
        OffsetResult result = { 0, 0, false, "AirSwim" };
        
        MODULEINFO modInfo = { 0 };
        GetModuleInformation(GetCurrentProcess(), (HMODULE)hModule, &modInfo, sizeof(MODULEINFO));
        
        DWORD dwFound = FindPattern(
            (DWORD)modInfo.lpBaseOfDll,
            modInfo.SizeOfImage,
            (BYTE*)airswim_SIG,
            (char*)airswim_MASK
        );
        
        if (dwFound)
        {
            result.offset = ExtractOffset(dwFound);
            result.bValid = true;
        }
        
        return result;
    }
    
    struct AllOffsets
    {
        OffsetResult localPlayer;
        OffsetResult health;
        OffsetResult skeleton;
        OffsetResult yaw;
        OffsetResult airswim;
        int scannedCount;
    };
    
    AllOffsets ScanAllOffsets(DWORD hModule)
    {
        AllOffsets results = { 0 };
        
        results.localPlayer = ScanLocalPlayer(hModule);
        results.health = ScanHealth(hModule);
        results.skeleton = ScanSkeleton(hModule);
        results.yaw = ScanYAW(hModule);
        results.airswim = ScanAirSwim(hModule);
        
        results.scannedCount = (results.localPlayer.bValid ? 1 : 0) +
                              (results.health.bValid ? 1 : 0) +
                              (results.skeleton.bValid ? 1 : 0) +
                              (results.yaw.bValid ? 1 : 0) +
                              (results.airswim.bValid ? 1 : 0);
        
        return results;
    }
}
