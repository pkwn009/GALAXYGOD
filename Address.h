//(*_*)(*V*)('.')(*_*)(*V*)('.')(*_*)(*V*)('.')(*_*)(*V*)('.')(*_*)(*V*)('.')(*_*)(*V*)('.')(*_*)(*V*)('.')(*_*)(*V*)('.')(*_*)(*V*)('.')(*_*)(*V*)('.')(*_*)(*V*)('.')//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////// Warz

#define OBJTYPE_HUMAN 0x20
#define OBJTYPE_HUMAN1 0x21
#define OBJTYPE_ZOMBIE1 0x20001
#define OBJTYPE_DroppedItem 0x240005

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define PHYSICS_Adr                         0x126FE90 - 0x400000        // ASSERT at file %s, line %d: g_pPhysicsWorld


#define localPlayer_Offset                  0xD0130                    // localPlayer - ASSERT at file %s, line %d: plr\n                       0x0D0340 - 0x0CF130
#define DISCONNECT_Offset                   0xD0134 + 0x4					// localPlayer + 4 
#define localPlayer_Xor                     0x8347816F                  //                                                                       0x581781B0 - 0x00774707 - 0x1497B068 - 0x8347816F 
#define OFFSET_WeaponP
#define AirSwim_Offset                      0x1374						// ASSERT AT FILE %S, LINE %D: WPN\N                                     0x1358 - 0x1378
#define WEAPON_XOR                          0xB2A5CA13					//									                                     0xFC9A43A5 - 0xB2A5CA13 - 0x11000000
#define GetWeapon_Offset                    0x123C                      //

#define OFFSET_Pickup                       0x127C                     // obj_gravestone                                                        0x1258 - 0x1280
#define Zelo_Clown3                        0x3D8                           //_root.api.setThreat
#define Zelo_Clown4                        0x3DC                           //_root.api.setThreat
#define OFFSET_Stamina                      0x12F0                     // PLAYER_DRINK                                                          0x12D8 - 0x12F8

#define pGame_Adr                           0x12DD5C8 - 0x400000        // clientgame - g_pClientLo ไม่ xor ให้กด Tab หาดู										 0x128BB98 - 0x12BA110
#define pGame_Xor                           0x28F51F6A                  //                                                                       0x1735146A - 0x7329531B - 0x00030000 - 0x00000000

#define pGameWorld_Adr                      0x12DD95C - 0x400000        // gameworld - Destroy ไม่ xor ให้กด Tab หาดู                               0x128BF6C - 0x12BA4A4
#define pGameWorld_Xor                      0xFC5AD98D                  //                                                                       0xFC5AD98D - 0x00070000 - 0x00000000


#define GetSkeleton_Offset                  0x1224                     // PrimaryWeaponBone   8B 91 E8 13 00 00                              0x1268 - 0x1228
#define GetBonecoeff_Offset                 0x1460                      //                    81 C2 18 16 00 00                               0x14A4 - 0x1464

#define GetYaw_Offset                       0x13E8                      // player%02d         F3 0F 11 83 A0 15 00 00 อันแรก                      0x142C - 0x13EC
#define OFFSET_YAW                          0x13EC                     // player%02d          F3 0F 11 83 A0 15 00 00 อันสอง 
#define OFFSET_Jump                         0x1354                      // PLAYER_JUMPING_F   F3 0F 10 80 18 15 00 00                            0x1338 - 0x1228

#define GetHealth_Offset                    0x4DC                       // InfoMsg_MaxHealthAlready                                              0x524 - 0x4DC

#define OFFSET_SafeZoneUnlock               0x15B0                     // data/shaders/texture/laserPointerDot.dds                              0x158C

#define GetPosition_Offset                  0x24                        // F3 0F 7E 07 66 0F D6 86 ?? ?? ?? ?? 8B 47 08                          0x54 - 0x24

#define GetObjType                          0x210                       // ASSERT at file %s, line %d: target && target->isObjType(OBJTYPE_H     0x264 - 0x210
#define NameLenAddress                      0x42C						//  81 C6 ? ? ? ? 42 - Killed by                                         0x418 - 0x438
#define NameAddress                         0x3EC						//   																	 0x3D8 - 0x3F8

#define XOR_OBJLIST_PTR	                    0x304CFD16			        // ASSERT at file %s, line %d: !bInited\n      44 0x13E1855C	
#define XOR_OBJLIST_MAX                     0x13E1855C                  // ASSERT at file %s, line %d: !bInited\n      2C 0x304CFD16

#define Zelo_Clown                        0x13C4     //  storecat_MEl             บน            movss   dword ptr [edi+13B4h], xmm0  หรือ fstp    dword ptr [edi+13B4h]
#define Zelo_Clown1                        0x388     //  _root.api.showSlots       Subบน เลื่อนบน   addss   xmm1, dword ptr [esi+3D8h] หรือ movss   dword ptr [esi+3D8h], xmm1