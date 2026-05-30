#pragma once
#pragma once
#include "Address.h"
class ClientGameLogic;
class AObject;
class ObjectManager;
class GameObject;
class obj_Player;

typedef ClientGameLogic* (__stdcall* tGetGame)(void);
tGetGame GetGame = (tGetGame)NULL;

typedef ObjectManager* (__stdcall* tGetGameWorld)(void);
tGetGameWorld GetGameWorld = (tGetGameWorld)NULL;

enum E_Bones
{
	Bip01_Head = 6,
	Bip01_R_Hand = 31,
};



enum EGameObjectType
{
	OBJTYPE_Human = 0x20,
};

class r3dRenderLayer
{
public:
	// ฟังชั่นทั่วไป 2 ไม่มี xor
	//char _0x0000[52];
	//DWORD BackBufferWidth;
	//DWORD BackBufferHeight;
	//char _0x003C[48];
	//LPDIRECT3DDEVICE9 pD3DDevice;
	//char _0x0070[336];
	//D3DXMATRIX ViewMatrix;
	//D3DXMATRIX InvViewMatrix;
	//D3DXMATRIX ProjMatrix;
	//char _0x0280[448];

	// ฟังชั่นทั่วไป 1 มี xor

	char _0x0000[24];
	DWORD BackBufferWidth;
	DWORD BackBufferHeight;
	char _0x0020[48];
	LPDIRECT3DDEVICE9 pD3DDevice; 
	char _0x0054[332];
	D3DXMATRIX ViewMatrix;
	D3DXMATRIX InvViewMatrix;
	D3DXMATRIX ProjMatrix;
	char _0x0260[480];

	D3DXMATRIX GetViewPosition()
	{
		D3DXMATRIX inverseView;
		return D3DXVECTOR3(inverseView._41, inverseView._42, inverseView._43);
	}
	
	bool WorldToScreenF(D3DXVECTOR3* vPos, D3DXVECTOR3* vOut, LPDIRECT3DDEVICE9 pDevice)
	{
		D3DXMATRIX mWorld;
		D3DVIEWPORT9 ViewPort;
		D3DXMatrixIdentity(&mWorld);
		pDevice->GetViewport(&ViewPort);
		D3DXVec3Project(vOut, vPos, &ViewPort, &(ProjMatrix), &(ViewMatrix), &mWorld);
		if (vOut->z >= 1 || vOut->z < 0 || vOut->x < 0 || vOut->y < 0 || ProjMatrix.m[3][3] == 1.f)
		{
			return false;
		}
		return true;
	}
};
class CArmory
{
public:

	char _0x0000[20]; //0x0000 
	char* szName; //0x0014 
	char _0x0018[72]; //0x0018 
	float m_fBulletGravity; //0x0060 
	float m_weaponVelocity; //0x0064 
	char _0x0068[28]; //0x0068 
	int m_Spread; //0x0084 
	char _0x0088[4]; //0x0088 
	int RecoilXored; //0x008C 
	char _0x0090[4]; //0x0090
	int FireRateXored; //0x0094
};
enum STORE_CATEGORIES
{
	storecat_INVALID = 0,
	storecat_Account = 1,
	storecat_Boost = 2,
	storecat_LootBox = 7,

	storecat_Armor = 11,
	storecat_Backpack = 12,
	storecat_Helmet = 13,
	storecat_HeroPackage = 16,

	storecat_FPSAttachment = 19,

	storecat_ASR = 20,	// Assault Rifles
	storecat_SNP = 21,	// Sniper rifles
	storecat_SHTG = 22,	// Shotguns
	storecat_MG = 23,	// Machine guns
	storecat_HG = 25,	// handguns
	storecat_SMG = 26,	// submachineguns
	storecat_GRENADE = 27,	// grenades and everything that you can throw. Mines shouldn't be in this group!!!
	storecat_UsableItem = 28,	// usable items
	storecat_MELEE = 29,   // melee items (knifes, etc)
	storecat_Food = 30,	// food 
	storecat_Water = 33,	// water

	storecat_NUM_ITEMS, // should be the last one!!
};
DWORD CallGetPlayer;
class ClientGameLogic
{
public:
	obj_Player* GetLocalPlayer()
	{
	obj_Player* pLocalPlayer = (obj_Player*)(*(DWORD*)((DWORD)(this) + localPlayer_Offset));

	pLocalPlayer = (obj_Player*)((DWORD)pLocalPlayer ^ localPlayer_Xor);

	return pLocalPlayer;
	}
};

DWORD pGetFirstObject = 0, pGetNextObject = 0;
class ObjectManager
{
public:
	char _0x0000[8];
	__int32 m_FrameId;
	char _0x000C[32];
	__int32 MaxObjects;
	char _0x0030[12];
	__int32 bInited;
	char _0x0040[4];
	DWORD pObjectArray;
	char _0x0048[1016];

	GameObject* GetFirstObject()
	{
		__asm
		{
			mov ecx, this
			call pGetFirstObject
		}
	}

	GameObject* GetNextObject(GameObject* obj)
	{
		__asm
		{
			push obj
			mov ecx, this
			call pGetNextObject
		}
	}

	DWORD getMaxObjects()
	{
		return MaxObjects ^ XOR_OBJLIST_MAX;
	}

	GameObject* getObject(int id)
	{
		if (getMaxObjects() > id && id > 0)
		{
			GameObject** pObjectList = (GameObject * *)(pObjectArray ^ XOR_OBJLIST_PTR);
			return (GameObject*)pObjectList[id];
		}
		return NULL;
	}
};


class AObject
{
	class AClass* Class;
	unsigned char _0004[0x4];
};

class CBone {
public:
	char* m_BoneName;
	char        pad_04[136];
	D3DXMATRIX  BoneMatrix;
	D3DXMATRIX  SomeMatrix;
};

class CBoneInfo {
public:
	char       pad_00[20];
	DWORD      oneNum;
	CBone* pBones;
};

class CSkeleton {
public:
	char       pad_00[40];
	CBoneInfo* BonePtr;
};

class GameObject : public AObject
{
public:
	char _0x0000[36];
	D3DXVECTOR3 vPos; //0x0024 
	char _0x0030[1040];

	D3DXVECTOR3 getPosition()
	{
		D3DXVECTOR3 vPlayer = *(D3DXVECTOR3*)((DWORD)(this) + GetPosition_Offset);
		return vPlayer;
	}

	EGameObjectType getObjType()
	{
		EGameObjectType ObjTypeFlags = *(EGameObjectType*)((DWORD)(this) + GetObjType);
		return ObjTypeFlags;
	}

	bool isObjType(EGameObjectType i)
	{
		return (getObjType() & i);
	}
};



class CWeaponAttachment
{
public:
	__int32 N00355CF6; //0x0000 
	__int32 ItemID; //0x0004 
	__int32 N00355CF8; //0x0008 
	__int32 N00355CF9; //0x000C 
	__int32 N00355CFA; //0x0010 
	__int32 N00355CFB; //0x0014 
	__int32 N00355CFC; //0x0018 
	__int32 N00355CFD; //0x001C 
};





class obj_Player
{
public:
	virtual void vFunc0();
	virtual void vFunc1();
	virtual void vFunc2();
	virtual void vFunc3();
	virtual void vFunc4();
	virtual void vFunc5();
	virtual void vFunc6();
	virtual void vFunc7();
	virtual void vFunc8();
	virtual void vFunc9();
	virtual void vFunc10();
	virtual void vFunc11();
	virtual void vFunc12();
	virtual void SetPosition(const D3DXVECTOR3& pos);

	char _0x0004[32];
	D3DXVECTOR3 vPos; //0x0024 
	char _0x0030[480]; //0x0030 
	int m_flags; //0x0210 
	char _0x0214[452]; //0x0214 
	DWORD m_NameXor; //0x03D8 
	char _0x03DC[60]; //0x03DC 
	int m_NameLength; //0x0418 
	char _0x041C[132]; //0x041C 
	int m_BackPackID; //0x04A0 
	int m_IsAlive; //0x04A4 
	char _0x04A8[12]; //0x04A8 
	float m_Health; //0x04B4 
	float m_Hunger; //0x04B8 
	float m_Thirst; //0x04BC 
	char _0x04C0[40]; //0x04C0 
	int m_LocalPlayerSafeZone; //0x04E8 
	char _0x04EC[2920]; //0x04EC 
	bool m_enableRendering; //0x1054 
	char _0x1055[3]; //0x1055 
	float standStillVisiblity; //0x1058 
	float walkVisibility; //0x105C 
	float runVisibility; //0x1060 
	float sprintVisibility; //0x1064 
	char _0x1068[16]; //0x1068 
	float walkNoise; //0x1078 
	float runNoise; //0x107C 
	float sprintNoise; //0x1080 
	float fireNoise; //0x1084 
	char _0x1088[8]; //0x1088 
	float smell; //0x1090 
	float smell2; //0x1094 
	char _0x1098[352]; //0x1098 
	CSkeleton* m_pSkeleton; //0x1220 
	int PlayerState; //0x11FC 
	int PlayerMoveDir; //0x1200 
	char _0x1204[12]; //0x1204 
	//CWeaponInfo* m_pWeaponPrimary; //0x1210 
	//CWeaponInfo* m_pWeaponSecondary; //0x1214 
	char _0x1218[20]; //0x1218 
	int m_SelectedWeapon; //0x122C 
	int m_PrevSelectedWeapon; //0x1230 
	bool m_isPressedFireTrigger; //0x1234 
	bool m_isAiming; //0x1235 
	bool m_isChnagedAiming1; //0x1236 
	bool m_isInScope; //0x1237 
	bool m_isFinishedAiming; //0x1238 
	char _0x1239[3]; //0x1239 
	float m_BloodTimer; //0x123C 
	char _0x1240[8]; //0x1240 
	float m_PickupTime; //0x1248 
	char _0x124C[32]; //0x124C 
	float lastRewardShowTime_; //0x126C 
	float bodyAdjust_x; //0x1270 
	float bodyAdjust_y[2]; //0x1274 
	int boneId_Bip01_Spine1; //0x127C 
	int boneId_Bip01_Spine2; //0x1280 
	int boneId_Bip01_Neck; //0x1284 
	int boneId_Bip01_LUpperArm; //0x1288 
	int boneId_Bip01_RUpperArm; //0x128C 
	int boneId_Bip01_Head; //0x1290 
	int boneId_Bip01_R_Hand; //0x1294 
	int boneId_Bip01_L_Hand; //0x1298 
	float m_SpeedBoost; //0x129C 
	float m_SpeedBoostTime; //0x12A0 
	float m_MorphineShotTime; //0x12A4 
	float m_BandagesEffectTime; //0x12A8 
	D3DXVECTOR3 plr_local_Velocity; //0x12AC 
	float plr_local_moving_speed; //0x12B8 
	float Height; //0x12BC 
	float m_Stamina; //0x12C0 
	float m_StaminaPenaltyTime; //0x12C4 
	char _0x12C8[16]; //0x12C8 
	float m_Breath; //0x12D8 
	float lastDamageRcvd; //0x12DC 
	float lastTimeHit; //0x12E0 
	int lastTimeHitBone; //0x12E4 
	D3DXVECTOR3 lastTimeHitForce; //0x12E8 
	float BloodEffect; //0x12F4 
	int bDead; //0x12F8 
	int m_bDead; //0x140C
	float TimeOfDeath; //0x12FC 
	STORE_CATEGORIES DeathDamageSource; //0x1300 
	D3DXVECTOR3 PosOfDeath; //0x1304 
	int TimeOfLastRespawn; //0x1310 
	int Dead_KillerID; //0x1314 
	bool DisableKillerView; //0x1318 
	bool bCrouch; //0x1319 
	bool bProne; //0x131A 
	bool bOnGround; //0x131B 
	float fHeightAboveGround; //0x131C 
	float JumpVelocity; //0x1320 
	float JumpStartTime; //0x1324 
	char _0x1328[84];
	D3DXVECTOR3 m_vRecoilCameraAngles; //0x137C 
	char _0x1388[44];
	float m_yaw; //0x13C4 
	float m_pitch; //0x13C8 
	char _0x13BC[12];
	float m_Speed; //0x13C8 
	float m_SpeedStrafe; //0x13CC 
	char _0x13D0[88];
	//D3DXMATRIX m_BoneCoeff; //0x145C 
	D3DXMATRIX DrawFullMatrix; //0x1468 
	D3DXMATRIX DrawFullMatrix_Localized; //0x14A8 
	D3DXMATRIX MoveMatrix; //0x14E8 
	char _0x1528[16];
	float afterRespawnTimer; //0x1538 
	float lastWeapDataRep; //0x153C 
	float lastTimeWeaponSwitch; //0x1540 
	D3DXVECTOR3 viewTargetPos; //0x1544 
	D3DXVECTOR3 viewTargetNorm; //0x1550 
	float m_ReticleTargetScale; //0x155C 
	float m_ReticleCurrentScale; //0x1560 
	bool m_isFemaleHero; //0x1564 
	char _0x1568[8];
	bool bAllowToUseWeapons; //0x1570
	class CWeapon
	{
	public:
		DWORD dwVTable; //0x0000 
		CWeaponAttachment* m_pSilencer; //0x0004 
		CWeaponAttachment* m_pScope; //0x0008 
		CWeaponAttachment* m_pFlashlight; //0x000C 
		CWeaponAttachment* m_pGrip; //0x0010 
		CWeaponAttachment* m_pAmmunition; //0x0014 
		char _0x0018[12]; //0x0018 
		DWORD m_xArmory; //0x0024 
		char _0x0028[24]; //0x0028 
		D3DXVECTOR3 N0EB362EA; //0x0040 
		DWORD    firerate; //0048
		char N0EB362ED[12]; //0x004C 
		float m_fBulletGravity; //0x0058 
		float m_fBulletSpeed; //0x005C 
		char _0x0060[28]; //0x0060 
		float m_fRateOfFire; //0x007C 
		float m_fRecoil; //0x0080 
		float m_fSpread1; //0x0084 
		float m_fSpread; //0x0088 
		float unk; //0x008C 
		float unk1; //0x0090 
		float unk2; //0x0094 
		char _0x0098[48]; //0x0098 
		float m_fTimeElapsed; //0x00C8 
		char _0x00CC[560]; //0x00CC 
		float m_ReloadTime; //0x02FC 
		char _0x0300[8]; //0x0300 
		__int32 m_FireMode; //0x0308 
		CWeapon* getArmory() {
			return (CWeapon*)(m_xArmory ^ WEAPON_XOR);
		}
	};
	CWeapon* WeaponS(void)
	{
		return *(CWeapon**)((DWORD)this + OFFSET_WeaponP + 0x04); // +4
	}
	D3DXVECTOR3 GetPosition()
	{
		return *(D3DXVECTOR3*)((DWORD)this + GetPosition_Offset);
	}

	CWeapon* WeaponP(void)
	{
		return *(CWeapon * *)((DWORD)this + GetWeapon_Offset);
	}

	void Stamina(float value)
	{
		*(float*)((DWORD)this + OFFSET_Stamina) = value;
	}

	void superJump(float value)
	{
		*(float*)((DWORD)this + OFFSET_Jump) = value; // PLAYER_JUMPING_F
	}

	float GetYAW()
	{
		return *(float*)((DWORD)this + GetYaw_Offset);
	}

	CSkeleton* m_Skeleton()
	{
		return *(CSkeleton**)((DWORD)this + GetSkeleton_Offset);
	}

	D3DXMATRIX m_BoneCoeff()
	{
		return *(D3DXMATRIX*)((DWORD)this + GetBonecoeff_Offset);
	}

	float Gethealth()
	{
		return *(float*)((DWORD)(this) + GetHealth_Offset);
	}

	bool isAlive()
	{
		return (this->Gethealth() > 0);
	}

		float GetPITCH()
	{
		return *(float*)((DWORD)this + OFFSET_YAW + 0x04); //player%
	}
};

