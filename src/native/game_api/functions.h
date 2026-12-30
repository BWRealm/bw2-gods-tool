#pragma once

// Non-member functions used by the supported game build.
inline HMODULE(__cdecl* CrashHandler__Initialise)(MINIDUMP_TYPE) =
    (HMODULE(__cdecl*)(MINIDUMP_TYPE))(0x005F1900);
inline int(__cdecl* Base__operatornew)(int OperatorID) = (int(__cdecl*)(int OperatorID))(0x004F70F0);
inline bool(__thiscall* MobileStatic__ToBeDeleted)(void* MobileStatic) =
    (bool(__thiscall*)(void* MobileStatic))(0x005AF8E0);
inline GCreatureBelief*(__thiscall* CreatureMental__GetBeliefAboutObject)(void* CreatureMental,
                                                                          void* GameThingWithPos) =
    (GCreatureBelief * (__thiscall*)(void* CreatureMental, void* GameThingWithPos))(0x0049CDF0);
inline DWORD(__thiscall* CreatureMental__AddBeliefAboutObject)(void* CreatureMental, void* Creature,
                                                               void* GameThingWithPos) =
    (DWORD(__thiscall*)(void* CreatureMental, void* Creature, void* GameThingWithPos))(0x0049D2E0);
inline unsigned int(__thiscall* CreatureSubActionAgenda__ClearSubActionAgenda)(
    void* CreatureSubActionAgenda) = (unsigned int(__thiscall*)(void* CreatureSubActionAgenda))(0x004C2030);
inline DWORD(__cdecl* CreatureSubActionArgumentBundle__CreatureSubActionArgumentBundle)(
    int ArgumentBundle, const char* Print,
    int CREATURE_ANIMATIONS) = (DWORD(__cdecl*)(int ArgumentBundle, const char* Print,
                                                int CREATURE_ANIMATIONS))(0x004C4140);
inline DWORD(__thiscall* CreatureSubActionAgenda__AddSubAction)(
    void* CreatureSubActionAgenda, int a2, DWORD* ArgumentBundle, int a4, int a5, int a6,
    float a7) = (DWORD(__thiscall*)(void* CreatureSubActionAgenda, int a2, DWORD* ArgumentBundle, int a4,
                                    int a5, int a6, float a7))(0x004C1EB0);
inline GMapCoords*(__cdecl* GUtils__GetRandomPosAroundCircle)(void* GUtils, void* MapCoords, float RandDist) =
    (GMapCoords * (__cdecl*)(void* GUtils, void* MapCoords, float RandDist))(0x007A69F0);
inline int(__cdecl* GCamera__TriggerEarthQuakePWave)(double) = (int(__cdecl*)(double))(0x00503500);
inline void(__cdecl* EffectValues__ApplyGeneralEffectToMapPos)(int EFFECT_TYPE_INFO, float LHPoint,
                                                               float LHPoint2, float, float, float) =
    (void(__cdecl*)(int EFFECT_TYPE_INFO, float LHPoint, float LHPoint2, float, float, float))(0x0059AA40);
inline void(__thiscall* GAlignment__CrudeSet)(void* a1,
                                              float a2) = (void(__thiscall*)(void* a1, float a2))(0x00588B00);
