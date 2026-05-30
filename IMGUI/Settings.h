class CBoolCvar
{
public:
CBoolCvar(PCHAR cCvarName) 
{
cName = cCvarName; 
}
BOOL SaveCvar(LPCTSTR lpAppName, LPCTSTR lpFileName);
BOOL LoadCvar(LPCTSTR lpAppName, BOOL bDefaultValue, LPCTSTR lpFileName);
LPCSTR cName;
BOOL bValue;
};

class CIntCvar
{
public:
CIntCvar(PCHAR cCvarName)
{ 
cName = cCvarName; 
}
BOOL SaveCvar(LPCTSTR lpAppName, LPCTSTR lpFileName);
INT LoadCvar(LPCTSTR lpAppName, INT iDefaultValue, LPCTSTR lpFileName);
LPCSTR cName;
INT iValue;
};

class CFloatCvar
{
public:
CFloatCvar(PCHAR cCvarName)
{ 
cName = cCvarName; 
}
BOOL SaveCvar(LPCTSTR lpAppName, LPCTSTR lpFileName);
BOOL LoadCvar(LPCTSTR lpAppName, FLOAT fDefaultValue, LPCTSTR lpFileName);
LPCSTR cName;
FLOAT fValue;
};


class Setting {
public : 
	bool esp_name;
	bool esp_nameV1;
	bool esp_boxplayer;
	bool esp_boxplayerV1;
	bool esp_boxplayerV2;
	bool esp_skeleton;
	bool มองเลือดสีรุ้ง;
	bool มองเส้นทาง;
	bool esp_distance;
	bool esp_healt;
	bool esp_healtV1;
	bool esp_Line;
	bool esp_LineV1;
	bool REDRAW;
	bool crossharidraw;
	bool showme;
	bool newaimbot;
	bool newaimbotV1;
	bool newaimbotV5;
	bool Packup;
	bool jump;
	bool GhotMode;
	bool Damag;
	bool Speed;
	bool Reload;
	int newaimbot_key;
	int newaimbot_keyV1;
	int newaimbot_keyV2;
	int aimbot_key;

	float Line_color[3] = { 1.f, 1.f, 1.f }; float distance_color[3] = { 1.f, 1.f, 1.f }; float healt_color[3] = { 1.f, 1.f, 1.f }; float skeleton_color[3] = { 1.f, 1.f, 1.f }; float espbox_player_color[3] = { 1.f, 1.f, 1.f }; float espname_color[3] = { 1.f, 1.f, 1.f };
	

	int aimtype;
	int OFGOD[100];
	int aimtypeV1;
	bool ลดแรงดีด;
	bool ลูกตรง;
	bool FastPickup;
	bool ปั้มยาไม่ดีเลย์;
	bool Stamina;
	bool SuperJump;
	bool มองกลางคืน;
	bool NoClip;
	bool Teleport;
	bool Invisble;
	bool SafeZoneUnlock;
	bool Disconnect;
	bool AirSwim;
	bool airswim;
	bool วิ่งทะลุ;
	bool dishp;
	bool เป้ากลางจอ;
	bool กันถ่ายจอ;
	bool ลดกระจายโดยการใส่แมส;
	bool ลดดีดโดยการไม่เสพ;
	bool CvarNightVision;
	bool วาปไปหา;
	bool ดึงมาหา;
	bool incdmg;
	/*bool ปั้มยา;*/


	bool noclip;
	int noclipkey;
	float speed;

	int swimkey;

	std::array<const char*, 3> targetNames = {
		{
			u8"ปิด",
			u8"หัว",
			u8"ตัว"
		}
	};
	std::array<const char*, 3> aimkey = {
		{
			u8"ปิด",
			u8"ซ้าย", // ขวา
			u8"ขวา" // ซ้าย
		}
	};

	std::array<const char*, 5> keytest = {
		"1",
		"2",
		"3",
		"4",
		"5"

	};

	std::array<const char*, 124> keyNames = {
		{
			"-",
			"Mouse 1",
			"Mouse 2",
			"Cancel",
			"Middle Mouse",
			"Mouse 4",
			"Mouse 5",
			"-",
			"Backspace",
			"Tab",
			"-",
			"-",
			"Clear",
			"Enter",
			"-",
			"-",
			"Shift",
			"Control",
			"Alt",
			"Pause",
			"Caps",
			"-",
			"-",
			"-",
			"-",
			"-",
			"-",
			"Escape", // 27 (if GetAsynKeyStatus() == 27) {return false;}
			"-",
			"-",
			"-",
			"-",
			"Space",
			"Page Up",
			"Page Down",
			"End",
			"Home",
			"Left",
			"Up",
			"Right",
			"Down",
			"-",
			"-",
			"-",
			"Print",
			"Insert",
			"Delete",
			"-",
			"0",
			"1",
			"2",
			"3",
			"4",
			"5",
			"6",
			"7",
			"8",
			"9",
			"-",
			"-",
			"-",
			"-",
			"-",
			"-",
			"-",
			"A",
			"B",
			"C",
			"D",
			"E",
			"F",
			"G",
			"H",
			"I",
			"J",
			"K",
			"L",
			"M",
			"N",
			"O",
			"P",
			"Q",
			"R",
			"S",
			"T",
			"U",
			"V",
			"W",
			"X",
			"Y",
			"Z",
			"-",
			"-",
			"-",
			"-",
			"-",
			"Numpad 0",
			"Numpad 1",
			"Numpad 2",
			"Numpad 3",
			"Numpad 4",
			"Numpad 5",
			"Numpad 6",
			"Numpad 7",
			"Numpad 8",
			"Numpad 9",
			"Multiply",
			"Add",
			"-",
			"Subtract",
			"Decimal",
			"Divide",
			"F1",
			"F2",
			"F3",
			"F4",
			"F5",
			"F6",
			"F7",
			"F8",
			"F9",
			"F10",
			"F11",
			"F12"
		}
	};

};

extern Setting setting;

//- Function-CheckBox
extern CBoolCvar CvarPlayerName;
extern CBoolCvar CvarPlayerDistance;
extern CBoolCvar CvarPlayerHealth;
extern CBoolCvar CvarPlayerWeapon;
extern CBoolCvar CvarPlayerBox;
extern CIntCvar  CvarPlayerBoxType;
extern CBoolCvar CvarPlayerTracers;
extern CBoolCvar CvarPlayerSkeleton;
extern CBoolCvar CvarBackpack;
extern CBoolCvar AirSwim;
extern CBoolCvar Disconnect;
extern CBoolCvar CvarPlayerRank;
extern CIntCvar CvarPlayerEspDistance;
extern CIntCvar pFov;
extern CBoolCvar CvarZombieName;
extern CBoolCvar CvarZombieDistance;
extern CBoolCvar CvarZombieBox;
extern CIntCvar  CvarZombieBoxType;
extern CBoolCvar CvarZombieTracers;
extern CBoolCvar CvarZombieSkeleton;
extern CIntCvar CvarZombieEspDistance;

extern CBoolCvar CvarItemName;
extern CBoolCvar CvarItemNameLegible;
extern CBoolCvar CvarAmountofAmmo;
extern CBoolCvar CvarItemBox;
extern CIntCvar CvarItemBoxType;
extern CBoolCvar CvarItemAmmo;
extern CBoolCvar CvarItemGuns;
extern CBoolCvar CvarItemGrenades;
extern CBoolCvar CvarItemConsumable;
extern CBoolCvar  CvarItemMelee;
extern CBoolCvar CvarItemFood;
extern CBoolCvar CvarItemWater;
extern CBoolCvar SNP;
extern CBoolCvar CvarItemWear;
extern CIntCvar CvarItemEspDistance;

// RADAR
extern CBoolCvar CvarRadar;
extern CBoolCvar CVarRadarBG;
extern CBoolCvar CVarRadarOutline;
extern CBoolCvar CVarRadarCross;
extern CBoolCvar CVarRadarClip;
extern CIntCvar CvarRadarX;
extern CIntCvar CvarRadarY;
extern CIntCvar CvarRadarSize;
extern CIntCvar CvarRadarZoom;
extern CIntCvar CvarRadarPingSize;
extern CIntCvar CvarBGOpacity;
extern CIntCvar CvarDivOpacity;
extern CBoolCvar CvarRadarFriendly;

// Stats & NPI
extern CBoolCvar CvarNPI;
extern CBoolCvar CvarStats;
extern CIntCvar CvarStatsX;
extern CIntCvar CvarStatsY;
extern CIntCvar CvarNPIX;
extern CIntCvar CvarNPIY;

// Aimbot
extern CBoolCvar CvarNewAimbot;
extern CBoolCvar CvarAimbotPlayer;
extern CBoolCvar CvarAimbot3;
extern CBoolCvar CvarAimbot2;
//extern CBoolCvar CvarplayBox1;
extern CBoolCvar CvarAutoAim;
extern CIntCvar CvarAimKey;
extern CIntCvar CvarAimBone;
extern CIntCvar CvarAimStyle;
extern CBoolCvar CvarAimCheckVis;
extern CBoolCvar CvarAimFriendly;
extern CBoolCvar CvarMagicBullets;
extern CBoolCvar CvarInstantKill;
extern CBoolCvar CvarNoRecoil;
extern CBoolCvar CvarNoSpread;
extern CBoolCvar CvarBulletDrop;
extern CBoolCvar CvarKnifeAim;
extern CBoolCvar CvarAutoShoot;
extern CBoolCvar CvarAutoPredict;
extern CBoolCvar CvarLimitFOV;
extern CBoolCvar CvarZombieAim;
extern CFloatCvar CvarLimitFOVScale;
extern CBoolCvar CvarSilentAim;
extern CIntCvar CvarShootDelay;

// VISUALS
extern CBoolCvar CvarShowAmmo;
extern CBoolCvar CvarShowAimBone;
extern CBoolCvar CvarCrosshair;
extern CBoolCvar CvarDayTime;

// MISC
extern CBoolCvar CvarDrawFps;
extern CBoolCvar CvarDrawTime;
extern CBoolCvar CvarDisableBreathing;
extern CBoolCvar CvarDrawStats;
extern CBoolCvar CvarNoBlood;
extern CBoolCvar CvarShowClock;
extern CBoolCvar CvarStamina;
extern CBoolCvar CvarNoBulletDrop;
extern CBoolCvar CvarNoSway;
extern CBoolCvar CvarRapidfire;
extern CBoolCvar CvarSuperJump;
extern CBoolCvar CvarSafeZoneUnlock;
extern CBoolCvar CvarWalkThroughWalls;
extern CBoolCvar CvarInstantPickup;
extern CBoolCvar CvarEnemyShield;
extern CBoolCvar CvarEnemyShieldPlayer;
extern CBoolCvar CvarEnemyShieldZombie;
extern CBoolCvar CvarNoFalldamage;
extern CBoolCvar CvarNoZombieDetection;
extern CBoolCvar CvarGhostMode;
extern CIntCvar CvarGhostKey;
extern CBoolCvar CvarNoClip;
extern CBoolCvar CvarplayerXYZ;
extern CBoolCvar WeaponHack;
extern CBoolCvar Superjump;
extern CBoolCvar SafeZone;
extern CBoolCvar CvarAutoDC;
extern CIntCvar CvarNoClipKey;
extern CFloatCvar CvarNoClipSpeed;
extern CBoolCvar CvarInstantDisconnect;
extern CIntCvar CvarInstantDisconnectKey;
extern CBoolCvar CvarNightVision;
extern CBoolCvar Pickup;
extern CBoolCvar CvarUnlimitedSprint;
extern CBoolCvar CvarIntantHit;
extern CBoolCvar  CvarWeaponVelocity;

//- Function-DropDown
extern CIntCvar  TypeHack1;
extern CIntCvar  TypeHack2;




