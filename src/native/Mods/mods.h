#pragma once

#include "pch.h"

#define DETOURS(NAME) if (DetourAttach((PVOID*)(&NAME), (PVOID)NAME ## _Detour)) { printf(" Failed to detour \n" #NAME); } else{ printf("Function " #NAME " is detoured.\n"); }
#define DETOURS_DETACH(NAME) if (DetourDetach((PVOID*)(&NAME), (PVOID)NAME ## _Detour)) { printf(" Failed to detach detour \n" #NAME); } else{ printf("Detoured function " #NAME " is detached.\n"); }

static void(__thiscall * GGame__ProcessTurn)(void* GGame) = (void(__thiscall*)(void* GGame))(0x005F9350);
static void(__thiscall * MenuSystem__ProcessFrontEnd)(void*) = (void(__thiscall*)(void*))(0x0056D3A0);

//global game instances
extern GGame* GGameInstance;

typedef DWORD GameEntity;

extern char fileName[MAX_PATH];

void __cdecl MainThread(HMODULE hModule);

#include "Game/GameEntity/entity.h"
#include "Game/Player/player.h"
class Mods :
    public Player
{
public:
    void __thiscall Process();
    void __thiscall DetoursProcess(bool isInit);
    void __thiscall StreetFormatInit(bool isActive = false);
    void __thiscall SetWindowedMode();
    void __thiscall StartPlaygroundGame(const CHAR* mapName);
    BOOL __thiscall IsGameInLoop();
    BOOL __thiscall IsGameRunning();
    bool checkDetours;
    clock_t clockBegin;
    clock_t clockCurrent;
    void __thiscall DebugMode();
    Player* myPlayerPtr = &myPlayer;
    Entity* myEntityPtr = &myEntity;
protected:
private:
    DWORD handle = (DWORD)GetModuleHandle(NULL);
    void __thiscall Hotkeys();
    GameEntity MenuSystem__IsGamePausedForMenu = 0x018ED490;
    void __thiscall CrashHandler();
};
extern Mods myMod;
extern Mods* myModPtr;
