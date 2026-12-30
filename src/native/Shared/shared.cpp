#include "pch.h"

const char BW2productName[] = "Black & White 2(tm)";

SHARED volatile bool		DLL_ACTIVE{ true };
SHARED volatile bool		DEBUG_MODE{ false };
SHARED volatile bool		HOTKEYS{ false };
SHARED volatile bool		WINDOWED_MODE{ false };
SHARED volatile bool		CRASH_HANDLER{ false };
SHARED volatile bool		GAME_LOOP_STATE{ false };
SHARED volatile bool        GAME_PAUSE_STATE{ false };
SHARED volatile char        P_LAND_NAME[MAX_PATH];
SHARED volatile double		P_CHEAT_TYPE[30][2];
SHARED volatile double		P_CURRENT_STATE_TYPE[30][2];
SHARED volatile double		C_CHEAT_TYPE[13][3];
SHARED volatile double		C_CURRENT_STATE_TYPE[13][3];
SHARED volatile double		P_ARMY_UNIT[5];
SHARED volatile double		G_GAME_THING[5][4];

EXTERN_DLL_EXPORT void __cdecl TerminateCheats() {

	DLL_ACTIVE = false;
}

EXTERN_DLL_EXPORT void __cdecl SetDebugMode(bool DEBUG_INFO) {

	DEBUG_MODE = DEBUG_INFO;
}

EXTERN_DLL_EXPORT void __cdecl EnableHotkeys(bool STATE_INFO) {

	HOTKEYS = STATE_INFO;
}

EXTERN_DLL_EXPORT void __cdecl EnableCrashHandler() {

	CRASH_HANDLER = true;
}

EXTERN_DLL_EXPORT bool __cdecl IsGameInLoop() {

	return GAME_LOOP_STATE;
}

EXTERN_DLL_EXPORT BOOL __cdecl IsGameRunning() {

	return GAME_PAUSE_STATE;
}

EXTERN_DLL_EXPORT int GetCreatureCheat(int cheatType) {

	if (cheatType == CREATURE::CHEAT_INFO::SIZE && C_CURRENT_STATE_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT] == 0)
		return (int)(35 + 100 * C_CURRENT_STATE_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT]);
	else
		return (int)(100 * C_CURRENT_STATE_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT]);
}

EXTERN_DLL_EXPORT void __cdecl SetCreatureCheat(int cheatType, int cheatState, int amount) {

	C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::CHEAT_STATE] = cheatState;
	C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT] = (float)(0.01 * amount);
}

EXTERN_DLL_EXPORT void __cdecl ForceCreatureActionOrAnimation(int cheatType, int cheatState, int ANIMATION_INFO,
	int ANIMATION_DURATION_INFO) {

	C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::CHEAT_STATE] = cheatState;
	C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT] = ANIMATION_INFO;
	C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::DURATION] = ANIMATION_DURATION_INFO;
}

EXTERN_DLL_EXPORT int __cdecl GetPlayerCheats(int cheatType) {

	if (cheatType == PLAYER::CHEAT_INFO::ALIGNMENT)
		return(int)(100 * P_CURRENT_STATE_TYPE[cheatType][PLAYER::CHEAT_INFO::AMOUNT]);
	else
		return(int)(P_CURRENT_STATE_TYPE[cheatType][PLAYER::CHEAT_INFO::AMOUNT]);
}

EXTERN_DLL_EXPORT void __cdecl SetPlayerCheats(int cheatType, int cheatState, int amount) {

	P_CHEAT_TYPE[cheatType][PLAYER::CHEAT_INFO::CHEAT_STATE] = cheatState;
	if (cheatType == PLAYER::CHEAT_INFO::ALIGNMENT)
		P_CHEAT_TYPE[cheatType][PLAYER::CHEAT_INFO::AMOUNT] = (float)(0.01 * amount);
	else
		P_CHEAT_TYPE[cheatType][PLAYER::CHEAT_INFO::AMOUNT] = (float)(amount);
}

EXTERN_DLL_EXPORT void __cdecl CreateArmyThing(int cheatType, int PLAYER_INFO, int ARMY_UNIT_INFO,
	int SIZE_INFO, int GENERATION_POINT_INFO) {

	P_ARMY_UNIT[PLAYER::PLATOON_INFO::PLAYER_INFO] = PLAYER_INFO;
	P_ARMY_UNIT[PLAYER::PLATOON_INFO::ARMY_UNIT_TYPE] = ARMY_UNIT_INFO;
	P_ARMY_UNIT[PLAYER::PLATOON_INFO::ARMY_UNIT_TYPE_SIZE] = SIZE_INFO;
	P_ARMY_UNIT[PLAYER::PLATOON_INFO::ARMY_UNIT_TYPE_GENERATION_POINT] = GENERATION_POINT_INFO;
	P_CHEAT_TYPE[cheatType][PLAYER::CHEAT_INFO::CHEAT_STATE] = PLAYER::CHEAT_INFO::ENABLED;
}

EXTERN_DLL_EXPORT void __cdecl SetInitialLevelOfPlayerArmyThing(int cheatType, int EXPERIENCE_TYPE, int EXPERIENCE_INFO) {

	P_ARMY_UNIT[PLAYER::PLATOON_INFO::EXPERIENCE_TYPE] = EXPERIENCE_TYPE;
	P_ARMY_UNIT[PLAYER::PLATOON_INFO::EXPERIENCE_AMOUNT] = EXPERIENCE_INFO;
	P_CHEAT_TYPE[cheatType][PLAYER::CHEAT_INFO::CHEAT_STATE] = PLAYER::CHEAT_INFO::ENABLED;
}

EXTERN_DLL_EXPORT void __cdecl StartPlaygroundGame(int cheatType, const CHAR* LAND_NAME_INFO) {

	strncpy((char*)P_LAND_NAME, LAND_NAME_INFO, sizeof(P_LAND_NAME));
	P_CHEAT_TYPE[cheatType][PLAYER::CHEAT_INFO::CHEAT_STATE] = PLAYER::CHEAT_INFO::ENABLED;
}

EXTERN_DLL_EXPORT void __cdecl CreateGameThingWithPos(int cheatType, int SCRIPT_OBJECT_TYPE, int entityInfo, int playerId) {

	G_GAME_THING[GAME_THING::INFO::TYPE][GAME_THING::INFO::TYPE_NAME] = SCRIPT_OBJECT_TYPE;
	G_GAME_THING[GAME_THING::INFO::TYPE][GAME_THING::INFO::GENUS_NAME] = entityInfo;
	G_GAME_THING[GAME_THING::INFO::TYPE][GAME_THING::INFO::OWNER_ID] = playerId;

	G_GAME_THING[cheatType][GAME_THING::INFO::CURRENT_STATE] = GAME_THING::INFO::ENABLED;
}

EXTERN_DLL_EXPORT void __cdecl SetGameEntityCheats(int cheatType, int cheatState, int amount) {

	G_GAME_THING[cheatType][GAME_THING::INFO::CURRENT_STATE] = cheatState;
	G_GAME_THING[cheatType][GAME_THING::INFO::AMOUNT] = amount;
}

EXTERN_DLL_EXPORT void __cdecl CreateVisualEffect(int visualEffectInfo, int scale, int duration) {

	G_GAME_THING[GAME_THING::ENTITY::VISUAL_EFFECT][GAME_THING::INFO::CURRENT_STATE] = GAME_THING::INFO::ENABLED;
	G_GAME_THING[GAME_THING::INFO::TYPE][GAME_THING::INFO::TYPE_NAME] = visualEffectInfo;
	G_GAME_THING[GAME_THING::INFO::TYPE][GAME_THING::INFO::SCALE] = scale;
	G_GAME_THING[GAME_THING::INFO::TYPE][GAME_THING::INFO::DURATION] = duration;
}
