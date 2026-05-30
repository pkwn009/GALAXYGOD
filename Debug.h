#include "define.h"

DWORD KUYHook(DWORD vtable, DWORD index, DWORD hook, DWORD org = NULL)
{
	DWORD addr = vtable + index * 4;
	DWORD tmp, prot;

	if (VirtualProtect((void*)addr, 4, PAGE_EXECUTE_READWRITE, &prot))
	{
		tmp = *(DWORD*)addr;
		*(DWORD*)addr = hook;

		VirtualProtect((void*)addr, 4, prot, NULL);

		return (org == NULL ? tmp : org);
	}
	return 0;
}

BOOL DataCompare(BYTE* pData, BYTE* bMask, char* szMask)
{
	for (; *szMask; ++szMask, ++pData, ++bMask)
		if (*szMask == 'x' && *pData != *bMask)
			return FALSE;

	return (*szMask == NULL);
}

DWORD FindPattern(HMODULE hModule, DWORD dwLen, BYTE* bMask, char* szMask, DWORD offset = 0)
{
	DWORD dwAddress = (DWORD)hModule + 0x1000;

	if (dwLen == 0)
	{
		MODULEINFO mi = { 0 };
		GetModuleInformation(GetCurrentProcess(), (hModule ? hModule : GetModuleHandle(NULL)), &mi, sizeof(mi));

		dwLen = mi.SizeOfImage - 0x1000;
	}

	for (DWORD i = 0; i < dwLen; i++)
	{
		if (IsBadReadPtr((void*)(dwAddress + i), 4) == 0 && DataCompare((BYTE*)(dwAddress + i), bMask, szMask))
		{
			return (DWORD)(dwAddress + i + offset);
		}
	}

	return 0;
}

PBYTE HookVTableFunction(PDWORD* dwVTable, PBYTE dwHook, DWORD Index)
{
	DWORD dwOld = 0;
	VirtualProtect((void*)((*dwVTable) + (Index * 5)), 5, PAGE_EXECUTE_READWRITE, &dwOld);

	PBYTE pOrig = ((PBYTE)(*dwVTable)[Index]);
	(*dwVTable)[Index] = (DWORD)dwHook;

	VirtualProtect((void*)((*dwVTable) + (Index * 5)), 5, dwOld, &dwOld);

	return pOrig;
}
