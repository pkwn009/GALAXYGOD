#pragma once
#include <array>
#include "IMGUI/Settings.h"
#include "d3d.h"
D3DXVECTOR3 pGetBonePosV1(obj_Player* pPlayer, INT i, D3DXVECTOR3* Pos)
{
	D3DXMATRIX v6, v7, BoneMatrix;

	D3DXMatrixRotationYawPitchRoll(&v6, 0.0, 1.570796251296997, 0.0);

	memcpy(&BoneMatrix, (const void*)(0x464 * i + pPlayer->m_Skeleton()->BonePtr->pBones->BoneMatrix), 0x40);

	D3DXMatrixMultiply(&BoneMatrix, &BoneMatrix, &pPlayer->m_BoneCoeff());
	D3DXMatrixMultiply(&v7, &v6, &BoneMatrix);

	Pos->x = v7._41;
	Pos->y = v7._42;
	Pos->z = v7._43;

	return v7;
}



D3DXVECTOR3 pGetBonePos(obj_Player* pPlayer, DWORD i, D3DXVECTOR3* Pos)
{
	if (!pPlayer || !pPlayer->m_Skeleton())
		return D3DXVECTOR3(0, 0, 0);

	if (!pPlayer->m_Skeleton()->BonePtr)
		return D3DXVECTOR3(0, 0, 0);

	D3DXMATRIX v6, v7, BoneMatrix;

	D3DXMatrixRotationYawPitchRoll(&v6, 0.0, 1.570796251296997, 0.0);
	BoneMatrix = pPlayer->m_Skeleton()->BonePtr->pBones[i].BoneMatrix;
	D3DXMatrixMultiply(&BoneMatrix, &BoneMatrix, &pPlayer->m_BoneCoeff());
	D3DXMatrixMultiply(&v7, &v6, &BoneMatrix);

	Pos->x = v7._41;
	Pos->y = v7._42;
	Pos->z = v7._43;

	return v7;
}
#define VectorCopy(a,b)            ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])
void DrawBoundingBox(D3DXVECTOR3 Min, D3DXVECTOR3 Max, DWORD color, LPDIRECT3DDEVICE9 pDevice)
{
	D3DXVECTOR3 v1, v2, v3, v4, v5, v6, v7, v8;

	VectorCopy(Min, v1);
	VectorCopy(Max, v8);
	VectorCopy(Min, v2);
	VectorCopy(Min, v3);
	VectorCopy(Min, v4);

	v2[0] = Max[0];
	v3[1] = Max[1];
	v4[0] = Max[0];
	v4[1] = Max[1];

	VectorCopy(v1, v5);
	v5[2] = Max[2];
	VectorCopy(v2, v6);
	v6[2] = Max[2];
	VectorCopy(v3, v7);
	v7[2] = Max[2];

	if (!pRenderer->WorldToScreenF(&v1, &v1, pDevice))
		return;

	if (!pRenderer->WorldToScreenF(&v2, &v2, pDevice))
		return;

	if (!pRenderer->WorldToScreenF(&v3, &v3, pDevice))
		return;

	if (!pRenderer->WorldToScreenF(&v4, &v4, pDevice))
		return;

	if (!pRenderer->WorldToScreenF(&v5, &v5, pDevice))
		return;

	if (!pRenderer->WorldToScreenF(&v6, &v6, pDevice))
		return;

	if (!pRenderer->WorldToScreenF(&v7, &v7, pDevice))
		return;

	if (!pRenderer->WorldToScreenF(&v8, &v8, pDevice))
		return;

	DrawLiness(pDevice, v1[0], v1[1], v2[0], v2[1], color);
	DrawLiness(pDevice, v1[0], v1[1], v3[0], v3[1], color);
	DrawLiness(pDevice, v1[0], v1[1], v5[0], v5[1], color);
	DrawLiness(pDevice, v2[0], v2[1], v4[0], v4[1], color);
	DrawLiness(pDevice, v2[0], v2[1], v6[0], v6[1], color);
	DrawLiness(pDevice, v3[0], v3[1], v4[0], v4[1], color);
	DrawLiness(pDevice, v3[0], v3[1], v7[0], v7[1], color);
	DrawLiness(pDevice, v4[0], v4[1], v8[0], v8[1], color);
	DrawLiness(pDevice, v5[0], v5[1], v6[0], v6[1], color);
	DrawLiness(pDevice, v5[0], v5[1], v7[0], v7[1], color);
	DrawLiness(pDevice, v7[0], v7[1], v8[0], v8[1], color);
	DrawLiness(pDevice, v6[0], v6[1], v8[0], v8[1], color);
}
void BoundingBox1(D3DXVECTOR3 vTargetOrigin, DWORD color, LPDIRECT3DDEVICE9 pDevice)
{
	D3DXVECTOR3 Min, Max;

	Min[0] = vTargetOrigin[0] - 0.50f;
	Min[1] = vTargetOrigin[1] - 0.10f; // foot plane ..  if u change this 
	Min[2] = vTargetOrigin[2] - 0.50f;

	Max[0] = vTargetOrigin[0] + 0.50f;
	Max[1] = vTargetOrigin[1] + 1.80f; // head plane ..  and this u can make it for items too
	Max[2] = vTargetOrigin[2] + 0.50f;

	DrawBoundingBox(Min, Max, color, pDevice);
}

void DrawSkeleton(obj_Player* player, D3DCOLOR dwColour)
{
	int aSkeleton[][2] = {
		{ 1, 2 },{ 2, 3 },{ 3, 4 },{ 4, 5 },{ 5, 6 },
		{ 5, 7 },{ 7, 8 },{ 8, 9 },{ 9, 10 },
		{ 5, 28 },{ 28, 29 },{ 29, 30 },{ 30, 31 },
		{ 53, 54 },{ 54, 55 },{ 55, 56 },
		{ 58, 59 },{ 59, 60 },{ 60, 61 },
		{ 53, 58 },
	};
	for (int i = 0; i < 20; ++i)
	{
		D3DXVECTOR3 Bone1;
		D3DXVECTOR3 Bone2;
		pGetBonePos(player, aSkeleton[i][0], &Bone1);
		pGetBonePos(player, aSkeleton[i][1], &Bone2);
		D3DXVECTOR3 Out1, Out2;

		pRenderer->WorldToScreenF(&Bone1, &Out1, pRenderer->pD3DDevice);
		pRenderer->WorldToScreenF(&Bone2, &Out2, pRenderer->pD3DDevice);
		DrawLine(pRenderer->pD3DDevice, Out1.x, Out1.y, Out2.x, Out2.y, dwColour);
	}
}

char* Name = new char[35];
char* GetName(DWORD ObjectAddress)
{
	int iNameLen = *(int*)(ObjectAddress + NameLenAddress);

	if (iNameLen > 0 && iNameLen < 35)
	{
		for (int x = 0; x < (iNameLen); x++)
		{
			Name[x] = *(unsigned char*)(ObjectAddress + NameAddress + x);
			Name[x] ^= x - 87;
		}
	}

	Name[iNameLen] = 0;
	return Name;
}

#define uint unsigned int

void AimHead(D3DXVECTOR3 HeadPos, LPDIRECT3DDEVICE9 pDevice)
{
	static uint ScreenCenterX = (pRenderer->BackBufferWidth / 2);
	static uint ScreenCenterY = (pRenderer->BackBufferHeight / 2);

	if (HeadPos.x != -1 && HeadPos.y != -1)
	{
		POINT Target;

		if ((DWORD)HeadPos.x > (ScreenCenterX)) {
			Target.x = HeadPos.x - (ScreenCenterX);
			Target.x /= 4;
			Target.x = +Target.x;
		}
		if ((DWORD)HeadPos.x < (ScreenCenterX)) {
			Target.x = (ScreenCenterX - HeadPos.x);
			Target.x /= 4;
			Target.x = -Target.x;
		}
		if ((DWORD)HeadPos.x == (ScreenCenterX)) {
			Target.x = 0;
		}
		if ((DWORD)HeadPos.y > (ScreenCenterY)) {
			Target.y = HeadPos.y - (ScreenCenterY);
			Target.y /= 4;
			Target.y = +Target.y;
		}
		if ((DWORD)HeadPos.y < (ScreenCenterY)) {
			Target.y = (ScreenCenterY - HeadPos.y);
			Target.y /= 4;
			Target.y = -Target.y;
		}
		if ((DWORD)HeadPos.y == (ScreenCenterY)) {
			Target.y = 0;
		}

		mouse_event(MOUSEEVENTF_MOVE, Target.x, Target.y, NULL, NULL);
	}
}

void InstantDisconnect()
{
	*(BOOL*)((DWORD)pGame + DISCONNECT_Offset) = false;
}

float GetHypotenuseFromCenter(D3DXVECTOR3* Point)
{
	float PositionX = 0;
	float PositionY = 0;
	float ScreenCenterX, ScreenCenterY;
	D3DXVECTOR3 Screen;

	ScreenCenterX = pRenderer->BackBufferWidth / 2;
	ScreenCenterY = pRenderer->BackBufferHeight / 2;

	if (pRenderer->WorldToScreenF(Point, &Screen, pRenderer->pD3DDevice) == FALSE)
		return 9999.0f;

	PositionX = Screen.x > ScreenCenterX ? Screen.x - ScreenCenterX : ScreenCenterX - Screen.x;
	PositionY = Screen.y > ScreenCenterY ? Screen.y - ScreenCenterY : ScreenCenterY - Screen.y;

	return sqrt(PositionX * PositionX + PositionY * PositionY);
}

obj_Player* GetTargetByCrosshair()
{
	obj_Player* pEntity = NULL;
	float fAngleLength = FLT_MAX;

	if (VALID(pGame))
	{
		obj_Player* g_pLocal = (obj_Player*)pGame->GetLocalPlayer();
		if (VALID(g_pLocal))
		{
			for (int i = 0; i < pGameWorld->getMaxObjects(); i++)
			{
				GameObject* object = pGameWorld->getObject(i);

				if (object == NULL || object == (GameObject*)localPlayer)
					continue;

				if (object && object->getObjType() == OBJTYPE_HUMAN || object && object->getObjType() == OBJTYPE_HUMAN1)
				{

					obj_Player* pTarget = (obj_Player*)object;

					if (VALID(pTarget))
					{

						D3DXVECTOR3 lPos, vHead;

						pGetBonePos(pTarget, Bip01_Head, &vHead);

						float AngleLength = GetHypotenuseFromCenter(&vHead);

						if (AngleLength < fAngleLength) // Nearer than last nearest enemy
						{
							pEntity = pTarget;
							fAngleLength = AngleLength;
						}
					}
				}
				//	object = pGameWorld->GetNextObject(object);
			}
		}
	}
	return pEntity;
}

void AimbotPlayer()
{
	obj_Player* pEntity = NULL;
	if (pGame)
	{
		obj_Player* g_pLocal = (obj_Player*)pGame->GetLocalPlayer();
		if (VALID(g_pLocal))
		{
			pEntity = GetTargetByCrosshair();

			if (!pEntity)
				return;

			if (!pEntity->isAlive())
				return;

			D3DXVECTOR3 lPos, vHead;
			//vHead = GetBonePos(pEntity, 6);
			pGetBonePos(pEntity, Bip01_Head, &vHead);

			D3DXVECTOR3 screenPos;
			pRenderer->WorldToScreenF(&vHead, &screenPos, pRenderer->pD3DDevice);

			D3DXVECTOR2 vAngles;
			if (pEntity != g_pLocal)
			{
				if (screenPos.y != 0 || screenPos.x != 0)
				{
					if (setting.newaimbot_key == 2) {
						if (GetAsyncKeyState(VK_RBUTTON)) //0x02 ขวา
						{
							if (setting.showme == false)
								if (!setting.showme) {
									switch (setting.aimtype) {
									case 1:
										AimHead(screenPos, pRenderer->pD3DDevice);
										break;
									case 2:
										AimHead(screenPos, pRenderer->pD3DDevice);
										break;
									case 3:
										AimHead(screenPos, pRenderer->pD3DDevice); // 15

										break;
									}
								}
						}
					}
					else if (setting.newaimbot_key == 1) {

						if (GetAsyncKeyState(VK_LBUTTON)) //0x02 ขวา
						{
							if (setting.showme == false)
								if (!setting.showme) {
									switch (setting.aimtype) {
									case 1:
										AimHead(screenPos, pRenderer->pD3DDevice);
										break;
									case 2:
										AimHead(screenPos, pRenderer->pD3DDevice);
										break;
									case 3:
										AimHead(screenPos, pRenderer->pD3DDevice);
										break;
									}
									//lookatPos(screenPos.x, screenPos.y + 15);
								}
						}

					}
				}
			}
		}
	}
}

void DrawXHair(LPDIRECT3DDEVICE9 pDevice, D3DCOLOR col1, D3DCOLOR col2)
{
	D3DVIEWPORT9 gViewPort;
	pDevice->GetViewport(&gViewPort);
	long ScreenCenterX = (long)gViewPort.Width / 2;//Horizontal Position
	long ScreenCenterY = (long)gViewPort.Height / 1.98;//Vertical Position

	D3DRECT rec1 = { ScreenCenterX - 8, ScreenCenterY, ScreenCenterX + 8 + 1, ScreenCenterY + 1 };
	D3DRECT rec2 = { ScreenCenterX, ScreenCenterY - 8, ScreenCenterX + 1, ScreenCenterY + 8 + 1 };
	pDevice->Clear(1, &rec1, D3DCLEAR_TARGET, col1, 0, 0);
	pDevice->Clear(1, &rec2, D3DCLEAR_TARGET, col1, 0, 0);

	D3DRECT rec3 = { ScreenCenterX - 2, ScreenCenterY, ScreenCenterX + 2 + 1, ScreenCenterY + 1 };
	D3DRECT rec4 = { ScreenCenterX, ScreenCenterY - 2, ScreenCenterX + 1, ScreenCenterY + 2 + 1 };
	pDevice->Clear(1, &rec3, D3DCLEAR_TARGET, col2, 0, 0);
	pDevice->Clear(1, &rec4, D3DCLEAR_TARGET, col2, 0, 0);
}

void Drawobject(LPDIRECT3DDEVICE9 pDevice)
{
	if (pGameWorld)
	{
		for (int i = 0; i < pGameWorld->getMaxObjects(); i++)
		{
			GameObject* object = pGameWorld->getObject(i);

			if (object == NULL || object == (GameObject*)localPlayer)
				continue;

			D3DCOLOR colESP;
			D3DXVECTOR3 headVec, screen, box, screenHead, vTargetDistance;
			if (object && object->getObjType() == OBJTYPE_HUMAN || object && object->getObjType() == OBJTYPE_HUMAN1)
			{
				obj_Player* player = (obj_Player*)object;
				if (VALID(player))
				{
					// วาป
					if (setting.วาปไปหา)
					{
						if (GetAsyncKeyState('G') & 200000)
						{

							localPlayer->SetPosition(player->GetPosition());

						}

					}

					// ดึง
					if (setting.ดึงมาหา)
					{
						if (GetAsyncKeyState('F'))
						{

							player->SetPosition(localPlayer->GetPosition());

						}
					}

					D3DXVec3Subtract(&vTargetDistance, &player->GetPosition(), &localPlayer->GetPosition());
					float flDistance = D3DXVec3Length(&vTargetDistance);
					pGetBonePos(player, Bip01_Head, &headVec);

					if (pRenderer->WorldToScreenF(&player->GetPosition(), &screen, pDevice))
					{
						if (pRenderer->WorldToScreenF(&headVec, &screenHead, pDevice))
						{
							if (setting.esp_boxplayer)
							{
								box.y = ((screen.y - screenHead.y) > 1.f) ? screen.y - screenHead.y : 1.f;
								box.x = box.y / 2.75f;

								D3DCOLOR boxcolor = D3DCOLOR_ARGB(255, int(setting.espbox_player_color[0] * 255.0f), int(setting.espbox_player_color[1] * 255.0f), int(setting.espbox_player_color[2] * 255.0));

								DrawLine(pDevice, screen.x - (box.x / 2), screen.y - box.y, screen.x - (box.x / 2) + box.x, screen.y - box.y, boxcolor);
								DrawLine(pDevice, screen.x - (box.x / 2) + box.x, screen.y - box.y, screen.x - (box.x / 2) + box.x, screen.y - box.y + box.y, boxcolor);
								DrawLine(pDevice, screen.x - (box.x / 2) + box.x, screen.y - box.y + box.y, screen.x - (box.x / 2), screen.y - box.y + box.y, boxcolor);
								DrawLine(pDevice, screen.x - (box.x / 2), screen.y - box.y + box.y, screen.x - (box.x / 2), screen.y - box.y, boxcolor);
							}
						}



						if (setting.esp_name)
						{
							GetName((DWORD)player);
							char PName[220];
							sprintf_s(PName, "%s", Name);
							D3DCOLOR namecolor = D3DCOLOR_ARGB(255, int(setting.espname_color[0] * 255.0f), int(setting.espname_color[1] * 255.0f), int(setting.espname_color[2] * 255.0));
							PrintText(screen.x, screen.y + 1, namecolor, "[%s]", Name);
							++i;
						}
						
						if (setting.esp_skeleton)
							DrawSkeleton(player, blue);
						
						if (setting.esp_distance)
						PrintText(screen.x + (box.x / 2) + 5, screen.y - box.y, blue, "[%0.1f]", flDistance);

						if (setting.esp_healtV1)
						{
							float flHealth = player->Gethealth();
							float phealth;

							DrawHealthBar1(pDevice, screen.x, screen.y, flHealth, 35, 5, D3DCOLOR_ARGB(255, 000, 255, 000));



						}

						if (CvarNightVision.bValue) //NVG
						{
							pDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, TRUE);
						}
						else {
							pDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
						}

						/* วิ่งทะลุ w a d s */
						if (setting.วิ่งทะลุ)
						{
							if (GetAsyncKeyState('W'))
							{
								float fNewYaw = localPlayer->GetYAW() - 90;

								float fPitchRad = localPlayer->GetPITCH() * (3.1415926 / 180);

								float fy = D3DXToRadian(fNewYaw);
								float fc = cos(fy);
								float fs = sin(fy);
								D3DXVECTOR3 move;

								move.z = -(fs * 0.20);
								move.y = +(0.35 * sin(fPitchRad));
								move.x = -(fc * 0.20);

								D3DXVECTOR3 FinalPos = localPlayer->vPos + move;

								localPlayer->SetPosition(FinalPos);
							}

							if (GetAsyncKeyState('D'))
							{
								float fNewYaw = localPlayer->GetYAW() + 180;
								float fy = D3DXToRadian(fNewYaw);
								float fc = cos(fy);
								float fs = sin(fy);
								D3DXVECTOR3 move;

								move.z = -(fs * 0.25);
								move.y = 0;
								move.x = -(fc * 0.25);

								D3DXVECTOR3 FinalPos = localPlayer->vPos + move;

								localPlayer->SetPosition(FinalPos);
							}

							if (GetAsyncKeyState('S'))
							{
								float fNewYaw = localPlayer->GetYAW() + 90;
								float fy = D3DXToRadian(fNewYaw);
								float fc = cos(fy);
								float fs = sin(fy);
								D3DXVECTOR3 move;

								move.z = -(fs * 0.25);
								move.y = 0;
								move.x = -(fc * 0.25);

								D3DXVECTOR3 FinalPos = localPlayer->vPos + move;

								localPlayer->SetPosition(FinalPos);
							}

							if (GetAsyncKeyState('A'))
							{
								float fNewYaw = localPlayer->GetYAW();
								float fy = D3DXToRadian(fNewYaw);
								float fc = cos(fy);
								float fs = sin(fy);
								D3DXVECTOR3 move;

								move.z = -(fs * 0.25);
								move.y = 0;
								move.x = -(fc * 0.25);

								D3DXVECTOR3 FinalPos = localPlayer->vPos + move;

								localPlayer->SetPosition(FinalPos);
							}
						}



						//if (setting.ลูกตรง)//ลูกตรง
						//{
						//	if (localPlayer->WeaponP() != NULL)// NO SPREAD
						//	{
						//		localPlayer->WeaponP()->getArmory()->m_Spread = -1;
						//	}
						//	if (localPlayer->WeaponS() != NULL)
						//	{
						//		localPlayer->WeaponS()->getArmory()->m_Spread = -1;
						//	}

						//	if (localPlayer->WeaponP() != NULL)// NO BULLET DROP
						//	{
						//		localPlayer->WeaponP()->getArmory()->m_fBulletGravity = 0.0f;
						//	}
						//	if (localPlayer->WeaponS() != NULL)
						//	{
						//		localPlayer->WeaponS()->getArmory()->m_fBulletGravity = 0.0f;
						//	}
						if (setting.esp_nameV1)
						{
							GetName((DWORD)player);
							char PName[220];
							sprintf_s(PName, "%s", Name);
							//D3DCOLOR namecolor = re(255, int(setting.espname_color[0] * 255.0f), int(setting.espname_color[1] * 255.0f), int(setting.espname_color[2] * 255.0));
							PrintText(screen.x, screen.y + 15, Pink, "[ชื่อ  %s]", Name);
							++i;
						}
						if (setting.esp_LineV1)
						{
							D3DVIEWPORT9 viewP;
							pDevice->GetViewport(&viewP);
							DWORD OnTopX = viewP.Width / 2;
							DWORD OnTopY = viewP.Y;
							//DrawLine(screen.x, screen.y, 1, 1, colESP);
						//	D3DCOLOR linecolor = D3DCOLOR_ARGB(255, int(setting.esp_Line_color[0] * 255.0f), int(setting.esp_Line_color[1] * 255.0f), int(setting.esp_Line_color[2] * 255.0));
							DrawLiness(pDevice, screen.x, screen.y, OnTopX, OnTopY, colESP);
						}

						if (setting.esp_boxplayerV1)
						{
							BoundingBox1(player->GetPosition(), Pink, pDevice);
						}

						if (setting.ลูกตรง)
						{
							if (localPlayer)
							{
								/////////////////////////////////////////////////////////////// No Spread
								if (localPlayer->WeaponP() != NULL)
								{
									localPlayer->WeaponP()->getArmory()->m_xArmory = 0;
								}
								if (localPlayer->WeaponS() != NULL)
								{
									localPlayer->WeaponS()->getArmory()->m_xArmory = 0;
								}

								if (localPlayer->WeaponP() != NULL)
								{
									localPlayer->WeaponP()->getArmory()->m_fBulletGravity = 0.0f;
								}
								if (localPlayer->WeaponS() != NULL)
								{
									localPlayer->WeaponS()->getArmory()->m_fBulletGravity = 0.0f;
								}
							}
						}

						//if (setting.ลูกตรง)
						//{
						//	if (localPlayer)
						//	{
						//		/////////////////////////////////////////////////////////////// No Recoil
						//		if (localPlayer->WeaponP() != NULL)
						//		{
						//			localPlayer->WeaponP()->getArmory()->RecoilXored = -1.0f;
						//		}
						//		if (localPlayer->WeaponS() != NULL)
						//		{
						//			localPlayer->WeaponS()->getArmory()->RecoilXored = -1.0f;
						//		}
						//		/////////////////////////////////////////////////////////////// Instan Hit
						//		if (localPlayer->WeaponP() != NULL)
						//		{
						//			localPlayer->WeaponP()->getArmory()->m_weaponVelocity = 9999;
						//		}
						//		if (localPlayer->WeaponS() != NULL)
						//		{
						//			localPlayer->WeaponS()->getArmory()->m_weaponVelocity = 9999;
						//		}

						//	}
						//}
						//if (setting.ลดแรงดีด)//ลดดีด
						//{
						//	if (localPlayer->WeaponP() != NULL) // NO RECOIL
						//	{
						//		localPlayer->WeaponP()->getArmory()->RecoilXored = -1.0f;
						//	}
						//	if (localPlayer->WeaponS() != NULL)
						//	{
						//		localPlayer->WeaponS()->getArmory()->RecoilXored = -1.0f;
						//	}
						//}

						if (setting.เป้ากลางจอ)
						{
							DrawXHair(pDevice, D3DCOLOR_XRGB(255, 255, 255), D3DCOLOR_XRGB(255, 000, 000));
						}
						
						if (setting.CvarNightVision) //NVG
						{
							pDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, TRUE);
						}
						else {
							pDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
						}


						/*pDevice->SetRenderState(D3DRS_ZFUNC, renderState);*/
	}

	                    if (setting.ปั้มยาไม่ดีเลย์)//_root.api.setThreat
	                    {
		                        *(float*)((DWORD)localPlayer + Zelo_Clown3) = 0;
		                        *(float*)((DWORD)localPlayer + Zelo_Clown4) = 0;
                        } 

						if (setting.esp_healt) 
						{
							float flHealth = player->Gethealth();
							float phealth;
							memcpy(&phealth, &flHealth, sizeof(flHealth));
							if (phealth > 100)
								phealth = 100;

							PrintText(screen.x + (box.x / 2) + 8, screen.y - box.y + 11, red, "%.0f", phealth);
						}

							if (setting.esp_Line)
							{
								D3DVIEWPORT9 viewP;
								pDevice->GetViewport(&viewP);
								DWORD OnTopX = viewP.Width / 2;
								DWORD OnTopY = viewP.Y;
								//DrawLine(screen.x, screen.y, 1, 1, colESP);
								D3DCOLOR Line = D3DCOLOR_ARGB(255, int(setting.Line_color[0] * 255.0f), int(setting.Line_color[1] * 255.0f), int(setting.Line_color[2] * 255.0));
								DrawLine(pDevice, screen.x, screen.y, OnTopX, OnTopY, Line);
							}
							//แก้ใหม่ตรงนี้แค่เทสไม่ได้เพิ่ม
							//if (setting.มองเลือดสีรุ้ง)
							//{
							//	float flHealth = player->Gethealth();
							//	float phealth;
							//	memcpy(&phealth, &flHealth, sizeof(flHealth));
							//	if (phealth > 100)
							//		phealth = 100;
							//	//D3DCOLOR healthcolor = D3DCOLOR_ARGB(255, int(setting.esp_Health_color[0] * 255.0f), int(setting.esp_Health_color[1] * 255.0f), int(setting.esp_Health_color[2] * 255.0));
							//	PrintText(screen.x, screen.y + 5, Red, "%.f", phealth);
							//	if (setting.มองเลือดสีรุ้ง)
							//	{
							//		DrawHealthBar1(pDevice, screen.x, screen.y, flHealth, 50, 10, Green);
							//	}
								//if (setting.มองเส้นทาง)
								//{
								//	//static uint center_x = (pRenderer->BackBufferWidth / 2);
								//	//static uint center_y = (pRenderer->BackBufferHeight / 2);

								//	D3DVIEWPORT9 viewP;
								//	pDevice->GetViewport(&viewP);
								//	static uint center_x = (pRenderer->BackBufferWidth / 2);
								//	static uint center_y = (pRenderer->BackBufferHeight / 2);
								//	//DrawLine(screen.x, screen.y, 1, 1, colESP);
								//	//D3DCOLOR Line = D3DCOLOR_ARGB(255, int(setting.Line_color[0] * 255.0f), int(setting.Line_color[1] * 255.0f), int(setting.Line_color[2] * 255.0));
								//	DrawLiness(pDevice, screen.x, screen.y, center_x, center_y, colESP);
								//	//DrawLine(pDevice, 
								//}
						}
					}
				}
			}
		}

