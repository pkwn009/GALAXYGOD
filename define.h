#pragma once
#include <Windows.h>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <conio.h>
#include <Psapi.h>
#include <mmsystem.h>
#include <algorithm>
#include <d3d9.h>
#include <d3dx9.h>
#include "tchar.h"
#include <wininet.h>
#include <winsock.h>
#include <urlmon.h>
#include <wininet.h>
#include <Winternl.h>
#include <wininet.h>
#include <string>
#include <tlhelp32.h>
#include <shlwapi.h>
#include <fstream>
#include <sstream>
#include <ostream>
#include <sddl.h>
#include <time.h>
#include <accctrl.h>
#include <aclapi.h>
#include <process.h>

#pragma comment(lib, "d3dx9.lib")
#pragma comment(lib, "d3d9.lib")
#pragma comment(lib, "WinMM.Lib")
#pragma comment(lib, "Psapi.lib")
#pragma comment(lib, "wsock32.lib")
#pragma comment (lib,"wininet.lib")
#pragma comment (lib, "urlmon.lib")
#pragma comment(lib, "shlwapi.lib")
#include "IMGUI/imgui.h"
#include "IMGUI/imgui_impl_dx9.h"
#include "IMGUI/imgui_internal.h"
#include "IMGUI/imguimenu.h"

using namespace std;

HMODULE hGameBase;
IDirect3DSurface9* CleanFrame;
IDirect3DSurface9* BackBuffer;
bool CLEANSCREEN = false;
static int endTick = 0;
static int endTicks = GetTickCount() + 120 * 1000;
static BOOL screenshot_taken = FALSE;

#include "Address.h"

#include "d3d.h"

#include "Debug.h"

class r3dRenderLayer* pRenderer = NULL;
class ClientGameLogic* pGame = NULL;
class ObjectManager* pGameWorld = NULL;

#include "Class.h"
#include "Call.h"

#include "REDRAW.h"
#pragma once
#include <PxScene.h> 
#include <PxSceneQueryReport.h> 
#include <PxShape.h>  
#include <foundation/PxVec3.h>
#include <foundation/PxTransform.h>
#include <foundation/PxPreprocessor.h>
#include <foundation/Px.h>

physx::PxSceneQueryFilterData& filterData = physx::PxSceneQueryFilterData(physx::PxSceneQueryFilterFlag::eSTATIC);


class CPhysicsWorld
{
public:
	char _0x0000[0x10];
	physx::PxScene* m_pPXScene;

	static CPhysicsWorld* Singleton()
	{
		return *(CPhysicsWorld**)((DWORD)hGameBase + PHYSICS_Adr);
	};
};

bool RayCast(D3DXVECTOR3 position, D3DXVECTOR3 direction, float length, physx::PxRaycastHit& pRayHit)
{
	CPhysicsWorld* pPhysicsWorld = CPhysicsWorld::Singleton();
	physx::PxSceneQueryFilterData& filterData = physx::PxSceneQueryFilterData(physx::PxSceneQueryFilterFlag::eSTATIC);
	return pPhysicsWorld->m_pPXScene->raycastSingle(physx::PxVec3(position.x, position.y, position.z), physx::PxVec3(direction.x, direction.y, direction.z), length, physx::PxSceneQueryFlag::eIMPACT | physx::PxSceneQueryFlag::eNORMAL | physx::PxSceneQueryFlag::eDISTANCE, pRayHit, filterData);
}

bool IsVisible(const D3DXVECTOR3& vPosition)
{
	D3DXVECTOR3 viewPosition = pRenderer->GetViewPosition();
	D3DXVECTOR3 vDistance = vPosition - viewPosition;
	D3DXVECTOR3 vUnitDirection;
	float tDistance = D3DXVec3Length(&vDistance);
	D3DXVec3Normalize(&vUnitDirection, &vDistance);

	physx::PxRaycastHit rayHitResult;
	if (!RayCast(viewPosition, vUnitDirection, tDistance, rayHitResult))
	{
		return true;
	}
	else
	{
		return false;
	}
}

void CameraCalculation(D3DXVECTOR3* vLocal)
{
	D3DXMATRIX mView = pRenderer->ViewMatrix;

	vLocal->x = -mView._41;
	vLocal->y = -mView._42;
	vLocal->z = -mView._43;

	D3DXMatrixTranspose(&mView, &mView);
	D3DXVec3TransformNormal(vLocal, vLocal, &mView);
}

FLOAT GetDistance(const D3DXVECTOR3& From, const D3DXVECTOR3& To)
{
	float Angle[3] = { 0, 0, 0 };
	Angle[0] = To.x - From.x;
	Angle[1] = To.y - From.y;
	Angle[2] = To.z - From.z;

	return sqrtf(Angle[0] * Angle[0] + Angle[1] * Angle[1] + Angle[2] * Angle[2]);
}

bool VisibleCheck(D3DXVECTOR3 Target, D3DXVECTOR3 me)
{
	physx::PxVec3 vCharacter;
	physx::PxRaycastHit pRayHit;

	D3DXVECTOR3 vUnitDirection;
	D3DXVECTOR3 vLocal;
	D3DXVECTOR3 vDistan;

	CPhysicsWorld* pPhysicsWorld = CPhysicsWorld::Singleton();

	physx::PxSceneQueryFilterData& filterData = physx::PxSceneQueryFilterData(physx::PxSceneQueryFilterFlag::eSTATIC);

	vUnitDirection = Target;
	vLocal = me;

	CameraCalculation(&vLocal);

	vDistan = vUnitDirection - vLocal;

	D3DXVec3Normalize(&vUnitDirection, &vDistan);

	vCharacter.x = vLocal.x;
	vCharacter.y = vLocal.y;
	vCharacter.z = vLocal.z;

	int ret = pPhysicsWorld->m_pPXScene->raycastSingle(physx::PxVec3(vCharacter.x, vCharacter.y, vCharacter.z), physx::PxVec3(vUnitDirection.x, vUnitDirection.y, vUnitDirection.z), 2000.0, physx::PxSceneQueryFlag::eIMPACT | physx::PxSceneQueryFlag::eNORMAL | physx::PxSceneQueryFlag::eDISTANCE, pRayHit, filterData, NULL, NULL);
	float dist = GetDistance(Target, me);
	if (pRayHit.distance < dist)
	{
		return FALSE;
	}
	else return TRUE;

	return true;
}