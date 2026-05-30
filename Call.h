#pragma once
obj_Player* localPlayer = NULL;

static ClientGameLogic* pGetGame() {
	ClientGameLogic* pGamePlus = (ClientGameLogic*)(*(DWORD*)((DWORD)hGameBase + pGame_Adr));

	pGamePlus = (ClientGameLogic*)((DWORD)pGamePlus ^ pGame_Xor);

	return pGamePlus; //GameWorld
}

static ObjectManager* GameWorld() {
	ObjectManager* pGamePlus = (ObjectManager*)(*(DWORD*)((DWORD)hGameBase + pGameWorld_Adr));

	pGamePlus = (ObjectManager*)((DWORD)pGamePlus ^ pGameWorld_Xor);

	return pGamePlus; //GameWorld
}

void Engine()
{
	while (pGame == 0)
	{
		GetGame = (tGetGame)((DWORD)pGetGame);
		pGame = GetGame();
		//Log->Write("\n pGame %p\n", pGame);
	}

	while (pGameWorld == 0)
	{
		GetGameWorld = (tGetGameWorld)((DWORD)GameWorld);
		pGameWorld = GetGameWorld();
		//Log->Write("\n pGameWorld %p\n", pGameWorld);
	}
}