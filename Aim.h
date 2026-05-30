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
DWORD GetAimKey()
{
	switch (MenuItem[9])
	{
	case 0:
		return 0x02;
		break;
	case 1:
		return 0x01;
		break;
	}
}
int GetAimHeight()
{
	switch (MenuItem[10])
	{
	case 0:
		return Bip01_Head;
		break;
	case 1:
		return Bip01_Spine2;
		break;
	}
}
void AimAtPos(float x, float y)
{
	DWORD ScreenCenterX = pRenderer->BackBufferWidth / 2;
	DWORD ScreenCenterY = pRenderer->BackBufferHeight / 2;

	float AimSpeed;
	float TargetX = 0;
	float TargetY = 0;

	if (MenuItem[19] == 0)
		AimSpeed = 5;
	else if (MenuItem[19] == 1)
		AimSpeed = 2;

	if (x != 0)
	{
		if (x > ScreenCenterX)
		{
			TargetX = -(ScreenCenterX - x);
			TargetX /= AimSpeed;
			if (TargetX + ScreenCenterX > ScreenCenterX * 2) TargetX = 0;
		}

		if (x < ScreenCenterX)
		{
			TargetX = x - ScreenCenterX;
			TargetX /= AimSpeed;
			if (TargetX + ScreenCenterX < 0) TargetX = 0;
		}
	}
	if (y != 0)
	{
		if (y > ScreenCenterX)
		{
			TargetY = -(ScreenCenterY - y);
			TargetY /= AimSpeed;
			if (TargetY + ScreenCenterY > ScreenCenterY * 2) TargetY = 0;
		}

		if (y < ScreenCenterX)
		{
			TargetY = y - ScreenCenterY;
			TargetY /= AimSpeed;
			if (TargetY + ScreenCenterY < 0) TargetY = 0;
		}
	}
	if (x && y && GetAsyncKeyState(GetAimKey()))
	{
		mouse_event(MOUSEEVENTF_MOVE, (DWORD)TargetX, (DWORD)TargetY, NULL, NULL);
	}
}

obj_Player* GetTargetByCrosshair()
{
	obj_Player* pEntity = NULL;
	float fAngleLength = FLT_MAX;

	if (VALID(pGame))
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

					//pGetBonePos(pTarget, Bip01_Head, &vHead);

					pGetBonePos(pTarget, GetAimHeight(), &vHead);//D3DXVECTOR3(pTarget->GetPosition().x, pTarget->GetPosition().y + GetAimHeight(), pTarget->GetPosition().z);

					float AngleLength = GetHypotenuseFromCenter(&vHead);

					if (AngleLength < fAngleLength) // Nearer than last nearest enemy
					{
						pEntity = pTarget;
						fAngleLength = AngleLength;
					}
				}
			}
		}
	}
	return pEntity;
}

float CalcDistance(D3DXVECTOR3 VecA, D3DXVECTOR3 VecB) {
	return sqrt(((VecA.x - VecB.x) * (VecA.x - VecB.x)) +
		((VecA.y - VecB.y) * (VecA.y - VecB.y)) +
		((VecA.z - VecB.z) * (VecA.z - VecB.z)));
}

obj_Player* GetTargetByDistance()
{
	obj_Player* Result = NULL;
	float fMaxDistance = 1000.0f;

	for (int i = 0; i < pGameWorld->getMaxObjects(); i++)
	{
		GameObject* object = pGameWorld->getObject(i);

		if (object == NULL || object == (GameObject*)localPlayer)
			continue;

		if (object && object->getObjType() == OBJTYPE_HUMAN || object && object->getObjType() == OBJTYPE_HUMAN1)
		{
			D3DXVECTOR3 PlayerEnd;
			obj_Player* pTarget = (obj_Player*)object;

			if (VALID(pTarget))
			{
				//pGetBonePos(pTarget, Bip01_Head, &PlayerEnd);

				pGetBonePos(pTarget, GetAimHeight(), &PlayerEnd);//D3DXVECTOR3(pTarget->GetPosition().x, pTarget->GetPosition().y + GetAimHeight(), pTarget->GetPosition().z);

				if (CalcDistance(localPlayer->GetPosition(), PlayerEnd) < fMaxDistance)
				{
					fMaxDistance = CalcDistance(PlayerEnd, localPlayer->GetPosition());
					Result = pTarget;
				}
			}
		}
	}

	return Result;
}

obj_Player* GetNextTarget(void)
{
	if (MenuItem[11] == 0)
		return GetTargetByCrosshair();

	if (MenuItem[11] == 1)
		return GetTargetByDistance();

	return GetTargetByCrosshair();
}

void AimBone()
{
	obj_Player* pEntity = NULL;
	pEntity = GetNextTarget();

	if (!pEntity)
		return;

	if (!pEntity->isAlive())
		return;

	D3DXVECTOR3 lPos, vHead;

	//pGetBonePos(pEntity, Bip01_Head, &vHead);

	pGetBonePos(pEntity, GetAimHeight(), &vHead);

	D3DXVECTOR3 screenPos;

	if (pRenderer->WorldToScreenF(&vHead, &screenPos, pRenderer->pD3DDevice))
	{
		bool isvisible = VisibleCheck(vHead, localPlayer->GetPosition());
		if (isvisible)
			if (MenuItem[8] == 1)
			{

				AimAtPos(screenPos.x, screenPos.y);
			}
		//	bool isvisible = VisibleCheck(vHead, localPlayer->GetPosition());
		//	if (isvisible)
		//	if (MenuItem[49] == 1)
		//{

		//	AimAtPos(screenPos.x, screenPos.y);
		//}

	}
}

