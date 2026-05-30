#include "define.h"

extern LRESULT ImGui_ImplDX9_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

WNDPROC oriWndProc = NULL;

bool isImGUiOK = false;

LRESULT CALLBACK hWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{

	if (ImGui_ImplDX9_WndProcHandler(hwnd, uMsg, wParam, lParam) && setting.showme )
	{
		return 1l;
	}

	return CallWindowProc(oriWndProc, hwnd, uMsg, wParam, lParam);
}

HRESULT APIENTRY hkEndScene(LPDIRECT3DDEVICE9 pDevice)
{
	static bool firstCall = true;
	if (firstCall == true)
	{
		D3DXCreateFontA(pDevice, 14, 0, FW_NORMAL, 1, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Arial", &pFont);
		firstCall = false;
	}

	if(pGame)
	{
		static DWORD renderState = 0;
		pDevice->GetRenderState(D3DRS_ZFUNC, &renderState);
		pDevice->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);

		localPlayer = pGame->GetLocalPlayer();
		if (localPlayer)
		{
			Drawobject(pDevice);
			AimbotPlayer();

			if (setting.NoClip)
			{
				if (GetAsyncKeyState('V'))
				{
					float fNewYaw = localPlayer->GetYAW() - 90;

					float fy = D3DXToRadian(fNewYaw);
					float fc = cos(fy);
					float fs = sin(fy);
					D3DXVECTOR3 move;

					move.z = -(fs * 0.12);
					move.y = +0.0f;
					move.x = -(fc * 0.12);

					D3DXVECTOR3 FinalPos = localPlayer->GetPosition() + move;

					localPlayer->SetPosition(FinalPos);
				}
			}

			if (setting.SafeZoneUnlock)
			{
				*(BOOL*)((DWORD)localPlayer + OFFSET_SafeZoneUnlock) = 1;
			}

			if (setting.Disconnect)
			{
				if (GetAsyncKeyState(VK_F2))
				{
					InstantDisconnect();
				}
			}

			if (setting.AirSwim)
			{
				if (GetAsyncKeyState('B'))
				{
					*(int*)((DWORD)localPlayer + AirSwim_Offset) = 1;
				}
			}

			if (setting.dishp)
			{
				if (localPlayer)
				{
					float Health = localPlayer->Gethealth();
					if (Health <= 20)
					{
						InstantDisconnect();
						setting.dishp = !setting.dishp;
					}
				}
			}
			if (setting.DrawCrosshair)
			{
				static uint center_x = (pRenderer->BackBufferWidth / 2);
				static uint center_y = (pRenderer->BackBufferHeight / 2);
				FillRGB(center_x - 20, center_y, 40, 1, Purple, pDevice);
				FillRGB(center_x, center_y - 20, 1, 40, Purple, pDevice);
				FillRGB(center_x - 17, center_y, 34, 1, blue, pDevice);
				FillRGB(center_x, center_y - 17, 1, 34, blue, pDevice);
				FillRGB(center_x - 14, center_y, 28, 1, cyan, pDevice);
				FillRGB(center_x, center_y - 14, 1, 28, cyan, pDevice);
				FillRGB(center_x - 11, center_y, 22, 1, Green, pDevice);
				FillRGB(center_x, center_y - 11, 1, 22, Green, pDevice);
				FillRGB(center_x - 9, center_y, 18, 1, Yellow, pDevice);
				FillRGB(center_x, center_y - 9, 1, 18, Yellow, pDevice);
				FillRGB(center_x - 6, center_y, 12, 1, Orange, pDevice);
				FillRGB(center_x, center_y - 6, 1, 12, Orange, pDevice);
				FillRGB(center_x - 3, center_y, 6, 1, Red, pDevice);
				FillRGB(center_x, center_y - 3, 1, 6, Red, pDevice);
			}
			if (setting.FastPickup)
			{
				float instantp = *(FLOAT*)((DWORD)localPlayer + OFFSET_Pickup);
				if (instantp >= 0.2f)
				{
					*(FLOAT*)((DWORD)localPlayer + OFFSET_Pickup) = 1.1f;
				}
			}

			if (setting.Stamina)
			{
				localPlayer->Stamina(+450);
			}

			if (setting.SuperJump)
			{
				if (GetAsyncKeyState(VK_SPACE))
				{
					localPlayer->superJump(25.f);
				}
				else
				{
					localPlayer->superJump(0);
				}
			}
		}

		pDevice->SetRenderState(D3DRS_ZFUNC, renderState);
	}
	if (!isImGUiOK)
	{
		ImGuiIO& io = ImGui::GetIO();
		io.DeltaTime = 1.0f / 60.0f;
		D3DDEVICE_CREATION_PARAMETERS d3dcp{ 0 };
		pDevice->GetCreationParameters(&d3dcp);
		io.Fonts->AddFontDefault();
		oriWndProc = (WNDPROC)SetWindowLongPtr(d3dcp.hFocusWindow,
		GWL_WNDPROC, (LONG)(LONG_PTR)hWndProc);
		ImGui_ImplDX9_Init(d3dcp.hFocusWindow, pDevice);
		UserInterface::Setstyle();
		setting.showme = true;
		isImGUiOK = true;
	}
	if (GetAsyncKeyState(VK_INSERT) & 1) {
		setting.showme = !setting.showme;
	}
	if (setting.showme)
		UserInterface::Drawmenu();
	return oEndScene(pDevice);
}

bool quitTWO = false;
DWORD VirtualMethodTableRepatchingLoopToCounterExtensionRepatching()
{
	do
	{
		Sleep(25);
		HookVTableFunction((PDWORD*)pRenderer->pD3DDevice, (PBYTE)hkEndScene, 42);
	} while (!quitTWO);

	return 1;
}

DWORD WINAPI MyThread(LPVOID)
{
	DWORD device = 0;
	DWORD dwRenderAddress = 0;
	
	while (!pRenderer)
	{
		dwRenderAddress = FindPattern(hGameBase, 0, (BYTE*)"\xA1\x00\x00\x00\x00\x56\x57\x8B\xF1", "x????xxxx");
		pRenderer = (r3dRenderLayer*)* (DWORD*)*(DWORD*)(dwRenderAddress + 1);
	}

	// ===== AUTO OFFSET SCANNER INITIALIZATION =====
	printf("[MAIN THREAD] Initializing Auto Offset Scanner...\n");
	ScannerInit::Initialize((DWORD)hGameBase);

	Engine();

	Sleep(3500);

	oEndScene = (tEndScene)HookVTableFunction((PDWORD*)pRenderer->pD3DDevice, (PBYTE)hkEndScene, 42);

	VirtualMethodTableRepatchingLoopToCounterExtensionRepatching();

	return 0L;
}

extern "C" __declspec(dllexport) BOOL WINAPI DllMain(_In_ HINSTANCE hiDLL, _In_ DWORD dwReason, _In_opt_ LPVOID lpReserved)
{
	switch (dwReason)
	{
	case DLL_PROCESS_ATTACH:
		DisableThreadLibraryCalls(hiDLL);
		hGameBase = GetModuleHandleA(NULL);
		CreateThread(nullptr, 0, MyThread, hiDLL, 0, nullptr);
		
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
	case DLL_PROCESS_DETACH:
		break;
		hGameBase = GetModuleHandleA(NULL);
		Beep(1000, 100);
		MessageBox(0, " GALAXYGOD X2 + Auto Offset Scanner ", " By. pkwn009 ", 0);
	}
	return TRUE;
}
