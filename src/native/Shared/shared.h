#pragma once
#include "pch.h"

extern const char BW2productName[];

#define EXTERN_DLL_EXPORT extern "C" __declspec(dllexport)
#define SHARED __declspec(allocate(".shared"))
#pragma section(".shared", read, write, shared)

extern SHARED volatile bool		    DLL_ACTIVE;
extern SHARED volatile bool		    DEBUG_MODE;
extern SHARED volatile bool			HOTKEYS;
extern SHARED volatile bool			WINDOWED_MODE;
extern SHARED volatile bool			CRASH_HANDLER;
extern SHARED volatile bool		    GAME_LOOP_STATE;
extern SHARED volatile bool         GAME_PAUSE_STATE;
extern SHARED volatile char         P_LAND_NAME[MAX_PATH];
extern SHARED volatile double       P_CHEAT_TYPE[30][2];
extern SHARED volatile double		P_CURRENT_STATE_TYPE[30][2];
extern SHARED volatile double       C_CHEAT_TYPE[13][3];
extern SHARED volatile double       C_CURRENT_STATE_TYPE[13][3];
extern SHARED volatile double       P_ARMY_UNIT[5];
extern SHARED volatile double	    G_GAME_THING[5][4];
