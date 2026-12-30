#pragma once
#include "pch.h"

extern DWORD StreetFormatTick_Orig;

struct loc;
extern loc* streetMouseLoc;

extern void* (__cdecl* bw2Alloc)(int size);
extern void(__thiscall* bw2EnlargeLocDequeue)(void* thisPtr, int somethingUsually1SoPutThatInHerePls);

extern float(__stdcall* bw2GetLocationY)(float x, float y);

void StreetFormatTickAsm();

struct locList;
bool __stdcall StreetMod(locList* list, loc* mouseLoc);
void __stdcall StreetModPost(locList* list);
