#ifndef BW2FUNCS
#define BW2FUNCS
#pragma once
#include "pch.h"

//Path Creator

static bool (__cdecl*			WindowedNotifyFunction)(bool) = (bool (__cdecl*)(bool))(0x00610F90);

//LHPlayerProfileLib
static CHAR* (*					LHPlayerProfileLib__GetMainDirectory)() = (CHAR * (*)())(0x00856DB0);
static CHAR* (*					LHPlayerProfileLib__GetProfileDirectory)() = (CHAR * (*)())(0x00856DC0);
static bool	 (*					LHPlayerProfileLib__Initialise)() = (bool(*)())(0x00858120);
static CHAR  (*					LHPlayerProfileLib__ReadIniFile)(void* a1, int a2) = (CHAR(*)(void* a1, int a2))(0x0086F140);
static void* (*					LHPlayerProfileLib__GetProfileNameFromFileName)(char* a2) = (void*(*)(char* a2))(0x00856C70);

//Game Menu
static BOOL (*					TurnOffMenu)() = (BOOL(*)())(0x009B10C0);

//CrashHandler
static HMODULE (__cdecl*		CrashHandler__Initialise)(MINIDUMP_TYPE) = (HMODULE (__cdecl*)(MINIDUMP_TYPE))(0x005F1900);

//MenuSystem

//ArmyBubble
static void (*					ArmyBubble_draw)() = (void (*)())(0x009F6DA0);
static void* (__cdecl*			ARMYBUBBLE_set_visibility)(float AlphaColour) = (void* (__cdecl*)(float AlphaColour))(0x009F69E0);

//custom
static DWORD* (__thiscall*		std__vectorwchar_t__push_back)(wchar_t* a1, wchar_t** a2) = (DWORD * (__thiscall*)(wchar_t* a1, wchar_t** a2))(0x008580B0);

//BW3DCore
static int(__thiscall*			BW3DCORE__BW3dcore__DrawTextA)(DWORD* BW3dcore, const char* a2) = (int(__thiscall*)(DWORD * BW3dcore, const char* a2))(0x00936600);
static bool(__cdecl*			BW3DCORE__BW3dcore__InitDebugText)() = (bool(__cdecl*)())(0x009351B0);
static int(__cdecl*				BW3DCORE__BW3dcore__printf)(DWORD *a1, const char* a2) = (int(__cdecl*)(DWORD * a1, const char* a2))(0x00936510);
static int(__thiscall*			BW3DCORE__BW3dcore__RenderingEnabled)(DWORD* BW3dcore) = (int(__thiscall*)(DWORD * BW3dcore))(0x00935570);
static DWORD(__stdcall*			BW3DCORE__NAPALM__LoadTexture)(const char*, int,int,int,int) = (DWORD(__stdcall*)(const char*, int, int, int, int))(0x009347C0);

//Device Diag
static int(__thiscall*			DeviceDiag__Show)(DWORD* DeviceDiag) = (int(__thiscall*)(DWORD * DeviceDiag))(0x009584B0);

//AmbientAnimal

//Field
static DWORD(__cdecl*			Field__Create)(DWORD* MapCoords, DWORD* Abode, DWORD* Town, float a4, int Scale, int a6, char a7, int a8)
								= (DWORD(__cdecl*)(DWORD * MapCoords, DWORD * Abode, DWORD * Town, float a4, int Scale, int a6, char a7, int a8))(0x0081FE90);
//Settings
static char* (__thiscall*		Settings__InitialiseToDefaults)(DWORD* Settings) = (char* (__thiscall*)(DWORD * Settings))(0x00615CF0);

//System Start
static signed int(__cdecl*		start_system)() = (signed int(__cdecl*)())(0x00611260);

//MultimapFixed

//LHScreen


//Armoury

static DWORD*(__thiscall*		BWMusicTypePub__Initialise)(DWORD* BWMusicTypePub) = (DWORD*(__thiscall*)(DWORD * BWMusicTypePub))(0x004F1150);
static DWORD(__thiscall*		BWMusicTypePub__CheckStatus)(DWORD* BWMusicTypePub) = (DWORD(__thiscall*)(DWORD * BWMusicTypePub))(0x004F0FF0);
static int(__thiscall*			BWMusicType__SetMusicFilename)(DWORD* BWMusicType, char* LHRefString) = (int(__thiscall*)(DWORD * BWMusicType, char* LHRefString))(0x004EE130);

//Road

//TexturePageBase
static DWORD(__stdcall*			TexturePageBase__LoadTexture)(char* TextureName) = (DWORD(__stdcall*)(char* TextureName))(0x00577B90);

//GBWMusicController

//RTDnamicCast
static DWORD(__cdecl*			RTDynamicCast)(DWORD* GameThing, int a2, DWORD*  a3, DWORD*  a4, DWORD* a5, DWORD* a6, int a7)
								= (DWORD(__cdecl*)(DWORD * GameThing, int a2, DWORD * a3, DWORD * a4, DWORD * a5, DWORD * a6, int a7))(0x00AD5589);
//Base
static int(__cdecl*				Base__operatornew)(int OperatorID) = (int(__cdecl*)(int OperatorID))(0x004F70F0);
static wchar_t*(__cdecl*		operator_new)(size_t OperatorID) = (wchar_t* (__cdecl*)(size_t OperatorID))(0x00AD355D);

//GameText
static bool(__cdecl*			GameText__Initialise)(const char* path, bool shouldRecompile) = (bool(__cdecl*)(const char* path, bool shouldRecompile))(0x00601520);
static DWORD(__cdecl*			GameText__GetIDFromSymbol)(const char* TEXT) = (DWORD(__cdecl*)(const char* TEXT))(0x00601490);
static DWORD(__cdecl*			GameText__GetTextFromSymbol)(const char* TEXT) = (DWORD(__cdecl*)(const char* TEXT))(0x006014C0);
static DWORD(__thiscall*		GTextSymbol__GetTextWithoutTags)(DWORD* TEXT) = (DWORD(__thiscall*)(DWORD * TEXT))(0x006012C0);
static DWORD(__thiscall*		GTextSymbol__GetText)(const char* TextSymbol) = (DWORD(__thiscall*)(const char* TextSymbol))(0x006012D0);

static int(*					swprintfs)(wchar_t* a1, const wchar_t* a2, ...) = (int(*)(wchar_t* a1, const wchar_t* a2, ...))(0x00AD6D04);

//MenuPane
static DWORD(__thiscall*		MenuPane_MainMenu__OneTimeInit)(DWORD* Menu) = (DWORD(__thiscall*)(DWORD* Menu))(0x00558A40);
static DWORD(__thiscall*		MenuPane_OptionsVideo__OneTimeInit)(DWORD* Menu) = (DWORD(__thiscall*)(DWORD * Menu))(0x0055CFF0);
static DWORD(__cdecl*			MenuControlButton__Create)(DWORD* Menu, int a2) = (DWORD(__cdecl*)(DWORD * Menu, int a2))(0x0052AE90);
static DWORD(__cdecl*			MenuControlLabel__Create)(DWORD* Menu, int a2) = (DWORD(__cdecl*)(DWORD * Menu, int a2))(0x0052E040);
static DWORD(__thiscall*		MenuControlLabel__Unk1)(DWORD* Menu, DWORD* a2) = (DWORD(__thiscall*)(DWORD * Menu, DWORD * a2))(0x00529EA0);
static DWORD(__thiscall*		MenuControlLabel__SetText)(void*, const wchar_t*) = (DWORD(__thiscall*)(void*, const wchar_t*))(0x0052F050);

//Mobile Static
static bool(__thiscall*			MobileStatic__ToBeDeleted)(void* MobileStatic) = (bool(__thiscall*)(void * MobileStatic))(0x005AF8E0);
static DWORD(__cdecl*			MobileStatic__Create)(DWORD* MobileStatic, int MobileStaticInfo, int, int, float, float) = (DWORD(__cdecl*)(DWORD * MobileStatic, int MobileStaticInfo, int, int, float, float))(0x005AF910);

//CTextUtilities

//Refinery

//GSetup
static int(__cdecl*				GSetup__FeatureMapCommandProcess)(int a2, CHAR* lpMultiByteStr) = (int(__cdecl*)(int a2, CHAR * lpMultiByteStr))(0x006161A0);

//TFC
static int(__cdecl*				__atexit)(void(__cdecl* a1)()) = (int(__cdecl*)(void(__cdecl * a1)()))(0x00C0FC70);
static void (__cdecl*			__tcf_5_720)() = (void (__cdecl*)())(0x00C0FC70);
static void(__cdecl*			__tcf_6_387)() = (void(__cdecl*)())(0x00C0FC60);
static void(__cdecl*			__tcf_7_198)() = (void(__cdecl*)())(0x00C0FC50);

//PlayerResearch


//Reaction
static int (__cdecl*			Reaction__CreateReaction)(DWORD* Reaction, unsigned int GameThingWithPos, DWORD* GPlayer, int PlayerID) = (int (__cdecl*)(DWORD * Reaction, unsigned int GameThingWithPos, DWORD * GPlayer, int PlayerID))(0x005C4590);

//LHRefString

//Abode


//GAbode


//WorkShop


//WallContainers
static char(__cdecl*			WallContainer__GetMeshFromTribeAndTech)(DWORD* LHRefString, int TRIBE_TYPE, int ABODE_NUMBER, int TYPE) = (char(__cdecl*)(DWORD * LHRefString, int TRIBE_TYPE, int ABODE_NUMBER, int TYPE))(0x007B8A50);

//GWallSectionInfo
static int(__cdecl*				GWallSectionInfo__GetIndexFromTribeAndTech)(int TRIBE_TYPE, unsigned int TECH_LEVEL) = (int(__cdecl*)(int TRIBE_TYPE, unsigned int TECH_LEVEL))(0x007BA5A0);

//LH3DWallBuildingData
static int(__thiscall*			LH3DWallBuildData__CreateModel)(DWORD* LH3DWallBuildData, DWORD* eax) = (int(__thiscall*)(DWORD * LH3DWallBuildData, DWORD * eax))(0x00A2E690);

//BuildingPlacementWall
static int(__fastcall*			BuildingPlacementWall__ProcessInHand)(DWORD* BuildingPlacementWall) = (int(__fastcall*)(DWORD * BuildingPlacementWall))(0x005E2060);

//BuildingPlacement
static DWORD(__thiscall*		BuildingPlacement__Create)(int, int a3, int BuildingType, int a5, char a6, int a7)
								= (DWORD(__thiscall*)(int, int a3, int BuildingType, int a5, char a6, int a7))(0x005D36B0);

//WallSegmentContainer
static int(__thiscall*			WallSegmentContainer__ProcessMesh)(DWORD* WallSegmentContainer, int a2, int a3) = (int(__thiscall*)(DWORD * WallSegmentContainer, int a2, int a3))(0x007BF580);
static void(__thiscall*			WallSegmentContainer__GenerateWallSegments)(DWORD* WallSegmentContainer, int a3, int a4, int a5) = (void(__thiscall*)(DWORD * WallSegmentContainer, int a3, int a4, int a5))(0x007C0B70);
static int(__cdecl*				WallSegmentContainer__TownGetTribeType)(DWORD* WallSegmentContainer) = (int(__cdecl*)(DWORD * WallSegmentContainer))(0x007BD9D0);

//HandMachine


//Morphable
static void(__thiscall*			Morphable__SetAlignment)(DWORD* PlayerHand, float AlignmentValue) = (void(__thiscall*)(DWORD * PlayerHand, float AlignmentValue))(0x005B14D0);
static void(__thiscall*			Morphable__UpdateMorphing)(DWORD* Morphable) = (void(__thiscall*)(DWORD * Morphable))(0x005B15E0);

//HandIcons
static int(__thiscall*			HandIcons__SetText)(DWORD* HandIcons, const wchar_t* a2) = (int(__thiscall*)(DWORD * HandIcons, const wchar_t* a2))(0x0051FF10);
static int(__thiscall*			HandIcons__SetBindableAction)(DWORD* HandIcons, int BINDABLE_ACTION_TYPE, int ARROW_TYPE) = (int(__thiscall*)(DWORD *HandIcons, int BINDABLE_ACTION_TYPE, int ARROW_TYPE))(0x0051FDD0);
static int(__thiscall*			HandIcons__SetDraw)(DWORD* HandIcons, bool Case) = (int(__thiscall*)(DWORD * HandIcons, bool Case))(0x0051FDB0);

//GGame



//GInterface


//VisualEffect

//VisualEffectCompoundSystem
static int(__thiscall*			VisualEffectCompoundSystem__SetColour)(DWORD* VisualEffect, int R, int G, int B, int Duration) = (int(__thiscall*)(DWORD * VisualEffect, int R, int G, int B, int Duration))(0x007DCA60);
static GVisualEffect*(__thiscall* VisualEffectCompoundSystem__SetScale)(void* VisualEffect, float* Scale) = (GVisualEffect*(__thiscall*)(void * VisualEffect, float* Scale))(0x007DCB90);

//VisualEffectContainer
static DWORD(__thiscall*		VisualEffectContainer__GetVisualPtr)(DWORD* VisualEffectContainer) = (DWORD(__thiscall*)(DWORD * VisualEffectContainer))(0x007DE780);

//VisualBase
static int(__thiscall*			VisualBase__RunVisualEffectAtPos)(DWORD* VisualBase, DWORD* LHPoint, bool Case) = (int(__thiscall*)(DWORD * VisualBase, DWORD * LHPoint, bool Case))(0x007CACA0);

//GPlayer



//Town


//TownJobManager

//TownImpressiveness
static bool(__thiscall*			TownImpressiveness__SetOverrideTotalImpressiveness)(DWORD* TownImpressiveness, bool IsOverwritten, float amount)
								= (bool(__thiscall*)(DWORD * TownImpressiveness, bool IsOverwritten, float amount))(0x00790C30);
//TownStatus


//GScript


//LHA__CEventPlayOptions
static int(__thiscall*			LHA__CEventPlayOptions__OverrideGainFaderSend)(void* CEventPlayOptions, int Fade, int PlayTimes) = (int(__thiscall*)(void* CEventPlayOptions, int Fade, int PlayTimes))(0x00853FD0);
static void(__thiscall*			LHA__CEventPlayOptions__OverridePitch)(void* GSamplePlayOptions, float Pitch) = (void(__thiscall*)(void* GSamplePlayOptions, float Pitch))(0x00853EB0);
static void(__thiscall*			LHA__CEventPlayOptions__OverrideGain)(void* GSamplePlayOptions, float a2, float a3) = (void(__thiscall*)(void* GSamplePlayOptions, float a2, float a3))(0x00853E90);

//Creature


//CreaturePhysical


//LH3DCreature


//CreatureDesire

//Creature Mental
static GCreatureBelief*(__thiscall*		CreatureMental__GetBeliefAboutObject)(void* CreatureMental, void* GameThingWithPos) = (GCreatureBelief * (__thiscall*)(void* CreatureMental, void* GameThingWithPos))(0x0049CDF0);
static DWORD(__thiscall*		CreatureMental__AddBeliefAboutObject)(void* CreatureMental, void* Creature, void* GameThingWithPos) = (DWORD(__thiscall*)(void* CreatureMental, void* Creature, void* GameThingWithPos))(0x0049D2E0);

//Creature SubActionAgenda
static unsigned int(__thiscall*	CreatureSubActionAgenda__ClearSubActionAgenda)(void* CreatureSubActionAgenda) = (unsigned int(__thiscall*)(void * CreatureSubActionAgenda))(0x004C2030);
static DWORD(__cdecl*			CreatureSubActionArgumentBundle__CreatureSubActionArgumentBundle)(int ArgumentBundle, const char* Print, int CREATURE_ANIMATIONS) = (DWORD(__cdecl*)(int ArgumentBundle, const char* Print, int CREATURE_ANIMATIONS))(0x004C4140);
static DWORD(__thiscall*		CreatureSubActionAgenda__AddSubAction)(void* CreatureSubActionAgenda, int a2, DWORD* ArgumentBundle, int a4, int a5, int a6, float a7) = (DWORD(__thiscall*)(void* CreatureSubActionAgenda, int a2, DWORD * ArgumentBundle, int a4, int a5, int a6, float a7))(0x004C1EB0);

//CreatureScript
static void(__thiscall*			Creature__ScriptAttachEffectToLeftHand)(void* Creature, void*LHPoint, float) = (void(__thiscall*)(void* Creature, void* LHPoint, float))(0x004BFEA0);
static void(__thiscall*			Creature__ScriptAttachEffectToRightHand)(void* Creature, void* LHPoint, float) = (void(__thiscall*)(void* Creature, void* LHPoint, float))(0x004BFEE0);

//Formation
static DWORD(__thiscall*		Formation__Formation)(DWORD* Formation) = (DWORD(__thiscall*)(DWORD * Formation))(0x00418390);

//Formation Movement
static int(__thiscall*			FormationMovement__SetStat)(DWORD* FormationMovement, int FORMATION_MOVEMENT_STAT, float Amount) = (int(__thiscall*)(DWORD * FormationMovement, int FORMATION_MOVEMENT_STAT, float Amount))(0x00419BF0);
static int(__thiscall*			FormationMovement__SetMyFormation)(DWORD* FormationMovement, signed int FORMATION_TYPE) = (int(__thiscall*)(DWORD * FormationMovement, signed int FORMATION_TYPE))(0x0041D3B0);
static int(__thiscall*			FormationMovement__ClearPointDataAgentLinks)(DWORD* FormationMovement) = (int(__thiscall*)(DWORD * FormationMovement))(0x0041A9D0);
static int(__thiscall*			FormationMovement__SetOrientationImmediately)(DWORD* FormationMovement, float Case) = (int(__thiscall*)(DWORD * FormationMovement, float Case))(0x0041DE00);
static int(__thiscall*			FormationMovement__GetAndSetBestPointForAllMembers)(DWORD* FormationMovement) = (int(__thiscall*)(DWORD * FormationMovement))(0x0041CEC0);
static void(__thiscall*			FormationMovement__ResetDesiredPosFlag)(DWORD* FormationMovement) = (void(__thiscall*)(DWORD * FormationMovement))(0x00419DB0);
static DWORD(__thiscall*		FormationMovement__ToBeDeleted)(DWORD* FormationMovement) = (DWORD(__thiscall*)(DWORD * FormationMovement))(0x0041C380);
static int(__thiscall*			FormationMovement__SetDesiredPosition)(DWORD* FormationMovement, DWORD* MapCoords, bool Case) = (int(__thiscall*)(DWORD * FormationMovement, DWORD * MapCoords, bool Case))(0x0041DF90);
static DWORD(__thiscall*		FormationMovement__FormationMovement)(DWORD* FormationMovement) = (DWORD(__thiscall*)(DWORD * FormationMovement))(0x0041CF30);
static DWORD(__thiscall*		FormationMovement__SetToZero)(DWORD* FormationMovement) = (DWORD(__thiscall*)(DWORD * FormationMovement))(0x0041A2D0);
static int(__thiscall*			FormationMovement__SetFocus)(DWORD* FormationMovement, int LHPoint) = (int(__thiscall*)(DWORD * FormationMovement, int LHPoint))(0x0041DEF0);
static int(__thiscall*			FormationMovement__SetIsDuringMarch)(DWORD* FormationMovement, bool Case) = (int(__thiscall*)(DWORD * FormationMovement, bool Case))(0x00419AF0);
static int(__thiscall*			FormationMovement__SetFormationCentre)(DWORD* Formation, DWORD* Mapcoords) = (int(__thiscall*)(DWORD * Formation, DWORD * MapCoords))(0x00419C60);
static DWORD(__thiscall*		FormationMovement__SetAllAgentsToPositions)(DWORD* FormationMovement) = (DWORD(__thiscall*)(DWORD * FormationMovement))(0x0041A540);
static int(__thiscall*			FormationMovement__SetPositionImmediately)(DWORD* FormationMovement, DWORD* MapCoords) = (int(__thiscall*)(DWORD * FormationMovement, DWORD * MapCoords))(0x00419AA0);
static void(__thiscall*			FormationMovement__GetAndSetNearestAgentForAllPoints)(DWORD* FormationMovement) = (void(__thiscall*)(DWORD * FormationMovement))(0x0041CFD0);
static DWORD(__thiscall*		FormationMovement__StopMovement)(DWORD* FormationMovement) = (DWORD(__thiscall*)(DWORD * FormationMovement))(0x0041E080);

//PlatoonFormationManager
static int(__thiscall*			PlatoonFormationManager__SetCircleFormation)(DWORD* Platoon) = (int(__thiscall*)(DWORD * Platoon))(0x00436740);
static int(__thiscall*			PlatoonFormationManager__SetState)(DWORD* Platoon, int FORMATION_TYPE_INFO) = (int(__thiscall*)(DWORD * Platoon, int FORMATION_TYPE_INFO))(0x00436B20);

//GInterfaceStatus

//Army

//ArmyUtils


//Platoon

//GPlatoon

//PlatoonActionManager
static int(__thiscall*			PlatoonActionManager__ExitCurrentAction)(DWORD* PlatoonActionManager) = (int(__thiscall*)(DWORD * PlatoonActionManager))(0x00432960);
static DWORD					PlatoonActionAgenda__IsFacePositionAvailable = 0x00800004;

//FlagBase
static void(__thiscall*			FlagBase__DrawBanner)(DWORD* FlagBase) = (void(__thiscall*)(DWORD * FlagBase))(0x00416B50);

//ArmyFlagBase

//PlatoonRecruitmentTent
static DWORD(__cdecl*			PlatoonRecruitmentTent__Create)(DWORD* MapCoords, DWORD* ArmyFlag, int TRIBE_TYPE) = (DWORD(__cdecl*)(DWORD * MapCoords, DWORD* ArmyFlag, int TRIBE_TYPE))(0x00443F30);

//Road
static int(__thiscall*			Road__ToBeDeleted)(DWORD* Road) = (int(__thiscall*)(DWORD * Road))(0x005C5FC0);

//GArmyFlagInfo
static DWORD (__cdecl*			GArmyFlagInfo__GetInfoFromTribeAndType)(int TRIBE_TYPE, signed int ARMY_UNIT_TYPE) = (DWORD(__cdecl*)(int TRIBE_TYPE, signed int ARMY_UNIT_TYPE))(0x00402C50);

//ArmyFlag


//Siegeweapon

//siegeWeaponFlag

//Object3D

//Object


//BWMusicType
static DWORD(__cdecl*			BWMusicType__Create)(int a1, int a2) = (DWORD(__cdecl*)(int a1, int a2))(0x004EE390);
static DWORD(__thiscall*		BWMusicTypeAlignment__BWMusicTypeAlignment)(DWORD* _this) = (DWORD(__thiscall*)(DWORD* _this))(0x004EF530);
static int(__thiscall*			BWMusicTypeAlignment__SwitchAlignment)(int a1, int a2) = (int(__thiscall*)(int a1, int a2))(0x004EF9C0);
static DWORD(__thiscall*		BWMusicTypeAlignment__PrePlay)(DWORD* BWMusicTypeAlignment) = (DWORD(__thiscall*)(DWORD * BWMusicTypeAlignment))(0x004EFCA0);

//GVillager

//Substate
static int(__thiscall*			SubState_Dead__EnterState)(DWORD* SubState_Dead__EnterState) = (int(__thiscall*)(DWORD * SubState_Dead__EnterState))(0x006B3320);
static int(__thiscall*			SubState_Healing__EnterState)(DWORD* SubState_Dead__EnterState) = (int(__thiscall*)(DWORD * SubState_Dead__EnterState))(0x006A8F90);
static int(__thiscall*			SubState_Healing__Process)(DWORD* SubstateVillager) = (int(__thiscall*)(DWORD * SubstateVillager))(0x006A8FE0);

//SubstateBase
static unsigned int(__fastcall* SubStateBase__PopTopState)(DWORD** SubStateBase) = (unsigned int(__fastcall*)(DWORD * *SubStateBase))(0x00689680);

//Villager

//VillagerInteractionManager


//GameThingWithPos

//LHPoint


//MapCoords



//GLandscape
static DWORD*(__cdecl*			GLandscape__ConvertMapCoordToLandscapePoint)(DWORD* MapCoords, DWORD* LHPoint) = (DWORD*(__cdecl*)(DWORD * MapCoords, DWORD * LHPoint))(0x004544D0);

//GLandAlignment


//TownCentre

//TownCentreStatue

static void(__cdecl*			operatordelete)(void* a1) = (void(__cdecl*)(void* a1))(0x00AD43C7);

//LH3DAnimPlayer
static int(__thiscall*			LH3DAnimPlayer__SetCurrentAnimation)(DWORD* LH3DAnimPlayer, void* LHRefString, float Duration) = (int(__thiscall*)(DWORD * LH3DAnimPlayer, void* LHRefString, float Duration))(0x00A3C7A0);
static DWORD(__cdecl*			LH3DAnimPlayer__GetAnimation)(void* LHRefString) = (DWORD(__cdecl*)(void* LHRefString))(0x00A3C6E0);

//AnimSystem
static int(__thiscall*			AnimSystem__AnimationPlayer__SetAnimation)(DWORD* AnimationSystem, void* AnimationName) = (int(__thiscall*)(DWORD * AnimationSystem, void* AnimationName))(0x0093F200);
static int(__thiscall*			AnimSystem__AnimationPlayer__QueueAnimation)(DWORD* AnimationSystem, void* AnimationName, float, float) = (int(__thiscall*)(DWORD * AnimationSystem, void* AnimationName, float, float))(0x0093E640);

//StateDriven

//StateStack
static DWORD(__thiscall*		StateStack__SetTopStatePlus)(DWORD* StateStack, int* GSUBSTATE, int a2, int Switch) = (DWORD(__thiscall*)(DWORD * StateStack, int* GSUBSTATE, int a2, int Switch))(0x00689110);
static unsigned int(__thiscall* StateStack__FindStateBelowTopWithID)(DWORD* StateStack, int GSUBSTATE) = (unsigned int(__thiscall*)(DWORD * StateStack, int GSUBSTATE))(0x00688ED0);
static unsigned int(__thiscall* StateStack__PopTopState)(DWORD* StateStack) = (unsigned int(__thiscall*)(DWORD * StateStack))(0x00688BC0);
static DWORD(__thiscall*		StateStack__CreateSubStateAtTopOfStack)(DWORD* StateStack, int StateId, int Switch) = (DWORD(__thiscall*)(DWORD * StateStack, int StateId, int Switch))(0x00688FD0);
static DWORD(__thiscall*		StateStack__SetTopState)(DWORD* StateStack, int StateId, int Switch) = (DWORD(__thiscall*)(DWORD * StateStack, int StateId, int Switch))(0x006890C0);
static DWORD(__thiscall*		StateStack__Clear)(DWORD* StateStack, int Switch) = (DWORD(__thiscall*)(DWORD * StateStack, int Switch))(0x00688B40);

//SubState_X
static bool(__thiscall*			SubState_MoveInPlatoon__Process)(DWORD* SubStateBase) = (bool(__thiscall*)(DWORD * SubStateBase))(0x00699C30);
static DWORD(__thiscall*		SubState_Dead__Process)(DWORD* SubState_Dead) = (DWORD(__thiscall*)(DWORD * SubState_Dead))(0x006B3560);

//Spell
static int(__cdecl*				Spell__FindSpellWithinRadius)(int SpellInfo, DWORD* MapCoords, float Radius) = (int(__cdecl*)(int SpellInfo, DWORD * MapCoords, float Radius))(0x00769AC0);

//GStream
static DWORD* (__cdecl*			GStream__FindNearestPosTo)(DWORD* GUtils, DWORD* , float ) = (DWORD * (__cdecl*)(DWORD * GUtils, DWORD *, float))(0x005C9B00);

//GUtils
static float(__cdecl*			GUtils__GetDistance)(float*, float*) = (float(__cdecl*)(float*, float*))(0x007A1B30);
static GMapCoords* (__cdecl*	GUtils__GetRandomPosAroundCircle)(void* GUtils, void* MapCoords, float RandDist) = (GMapCoords * (__cdecl*)(void* GUtils, void* MapCoords, float RandDist))(0x007A69F0);
static float (__cdecl*			GUtils__GetDistanceInMetres)(void* GUtils, void* MapCoords) = (float(__cdecl*)(void* GUtils, void* MapCoords))(0x007A3B60);
static DWORD* (__cdecl*			GUtils__Spiral)(void*, void*) = (DWORD * (__cdecl*)(void*, void*))(0x007A20F0);


static int(__thiscall*			GAudioObjectAtmos__Delete)(DWORD* GAudioObjectAtmos) = (int(__thiscall*)(DWORD * GAudioObjectAtmos))(0x004E8250);
static void(__thiscall*			GAudioObjectAtmos__CreateObjectAtmos)(DWORD* Object, unsigned int a2) = (void(__thiscall*)(DWORD * Object, unsigned int a2))(0x004E8370);
static DWORD(__cdecl*			GAudioObjectAtmos__Create)(DWORD* GameThingWithPos, int ATMOS_OBJECT_TYPE, ...) = (DWORD(__cdecl*)(DWORD * GameThingWithPos, int ATMOS_OBJECT_TYPE, ...))(0x004E8030);
static int(__thiscall*			GAudioObjectAtmos__PromoteChannel)(DWORD* GAudioObjectAtmos, DWORD a2, float a3, float a4, float a5) = (int(__thiscall*)(DWORD * GAudioObjectAtmos, DWORD a2, float a3, float a4, float a5))(0x004E8290);
static DWORD(__cdecl*			GAudioObjectAtmos__FindObjectAtmos)(DWORD* GAudioObjectAtmos,int GameThingWithPos) = (DWORD(__cdecl*)(DWORD * GAudioObjectAtmos, int GameThingWithPos))(0x004E8680);

//FloatyNumber
static DWORD(__cdecl*			FloatyNumber__Create)(int* LHPoint) = (DWORD(__cdecl*)(int* LHPoint))(0x007CC140);
static void(__thiscall*			FloatyNumber__SetIcon)(DWORD* FloatyNumber, int FLOATY_ICON) = (void(__thiscall*)(DWORD * FloatyNumber, int FLOATY_ICON))(0X007CC000);

//MicroClimate


//TerrainEffect
static DWORD(__cdecl*			TerrainEffect__MaxAbsAttributeCircleFalloff)(int a1, DWORD LHPoint, DWORD GAltitude, float AlignmentValue, float Radius, float BlendDuration)
								= (DWORD(__cdecl*)(int a1, DWORD  LHPoint, DWORD  GAltitude, float AlignmentValue, float Radius, float BlendDuration))(0x00A06910);
//GameCell
static DWORD(__thiscall*		GameCell__GetAltitude)(DWORD* LHPoint) = (DWORD(__thiscall*)(DWORD * LHPoint))(0x006E2A00);

//InfluenceConvexHull
static bool(__thiscall*			InfluenceConvexHull__IsPointWithinHull)(DWORD* InfluenceConvexHull, DWORD* LHPoint, bool Case) = (bool(__thiscall*)(DWORD * InfluenceConvexHull, DWORD * LHPoint, bool Case))(0x005A7AF0);

//GCamera
static int (__cdecl*			GCamera__TriggerEarthQuakePWave)(double) = (int (__cdecl*)(double))(0x00503500);
static int(__cdecl*				GCamera__TriggerEarthQuakeSWave)(double) = (int(__cdecl*)(double))(0x00503560);


static GLHPoint* (__thiscall*	GCamera__GetPosition)(void* GCamera, void* LHPoint) = (GLHPoint * (__thiscall*)(void* GCamera, void* LHPoint))(0x00503680);
static GCamera* (__thiscall*	GCamera__SetPositionAndFocus)(DWORD* GCamera, DWORD* LHPoint, DWORD* LHPointFocusPos) = (GCamera * (__thiscall*)(DWORD * GCamera, DWORD * LHPoint, DWORD * LHPointFocusPos))(0x00504540);
static GCamera*(__thiscall*		GCamera__SetFocus)(DWORD* GCamera, DWORD* LHPoint) = (GCamera *(__thiscall*)(DWORD* GCamera, DWORD * LHPoint))(0x00502730);
static GCamera* (__thiscall*	GCamera__SetPosition)(DWORD* GCamera, DWORD* LHPoint) = (GCamera * (__thiscall*)(DWORD * GCamera, DWORD * LHPoint))(0x005025F0);
static GCamera* (__thiscall*	CameraModeScript__SetCameraPosition)(DWORD* CameraModeScript, DWORD* LHPoint) = (GCamera * (__thiscall*)(DWORD * CameraModeScript, DWORD * LHPoint))(0x0051BE00);
static GCamera* (__thiscall*	Zoomer3d__SetPosition)(DWORD* Zoomer3d, DWORD* LHPoint) = (GCamera * (__thiscall*)(DWORD * Zoomer3d, DWORD * LHPoint))(0x005022C0);

//TerrainEngine
static int(__thiscall*			TerrainEngine__Terrain__SetAlignment)(void* , float Amount) = (int(__thiscall*)(void*, float Amount))(0x009F9AF0);

//EffectValues
static void(__cdecl*			EffectValues__ApplyGeneralEffectToMapPos)(int EFFECT_TYPE_INFO, float LHPoint, float LHPoint2, float, float, float)
								= (void(__cdecl*)(int EFFECT_TYPE_INFO, float LHPoint, float LHPoint2, float, float, float))(0x0059AA40);
static float(__cdecl*			Influence__CalculatePlayerInfluence)(DWORD* MapCoords, DWORD* GPlayer, int PlayerID, int, int) = (float(__cdecl*)(DWORD * MapCoords, DWORD * GPlayer, int PlayerID, int, int))(0x005A73D0);

static int(*					ReturnTrue)() = (int(*)())(0x00517AB0);

static void(__thiscall*			DialogManager__RequestDialog)(BYTE* _this, DWORD* a2) = (void(__thiscall*)(BYTE * _this, DWORD * a2))(0x004E2080);

static int(__thiscall*			DidYouKnow__PlayDYKSound)(void* _this) = (int(__thiscall*)(void* _this))(0x008520A0);

static void(__thiscall*			GAlignment__CrudeSet)(void* a1, float a2) = (void(__thiscall*)(void * a1, float a2))(0x00588B00);

static DWORD(__cdecl*			TerminalObject__Create)(DWORD* TerminalObj, int* a2) = (DWORD(__cdecl*)(DWORD * TerminalObj, int* a2))(0x0061ACF0);

static void(__thiscall*			Reactable__ToBeDeleted)(DWORD* ObjectAny) = (void(__thiscall*)(DWORD * ObjectAny))(0x0067F700);

static unsigned int(__thiscall* MenuManager__SetTabPositions)(DWORD* _this) = (unsigned int(__thiscall*)(DWORD * _this))(0x00530B20);

static const char(__cdecl*		LH3DWallBuildData__NameForTribe)(int a1) = (const char(__cdecl*)(int a1))(0x00A2A1D0);

static DWORD(__thiscall*		ecxDirector)(void*) = (DWORD(__thiscall*)(void*))(0x009C7FF0);

#endif
