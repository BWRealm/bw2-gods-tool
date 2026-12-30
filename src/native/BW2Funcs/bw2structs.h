#pragma once

#ifndef _BW2STRUCTS_H
#define _BW2STRUCTS_H

struct GGame;
struct GMapCoords;
struct GLHPoint;
struct GPlayer;
struct GTown;
struct GTownImpressiveness;
struct GAlignment;
struct GTownCenter;
struct GTownJobManager;
struct GTownStatus;
struct GArmoury;
struct GWorkShop;
struct GAbode;
struct GCreature;
struct GVillager;
struct GTownCenter;
struct GetGSamplePlayOption;
struct GObject3D;
struct GRoad;
struct GVisualEffect;
struct GMicroclimate;
struct GArmyFlag;
struct GGameThingWithPos;
struct GPlatoonActionManager;
struct GFormationMovement;
struct GVisualBase;
struct GAudioSFX;
struct GFormationAgentContainer;
struct GPlatoonStats;
struct GPlatoon;
struct GHandMachine;
struct GInterfaceStatus;
struct GObject;
struct GHelpSystem;
struct GCreaturePhysical;
struct GCreatureMental;
struct GCreatureEmotional;
struct GCreatureDesires;
struct GCreatureBelief;
struct GCreaturePlan;
struct GCreatureSubActionAgenda;
struct GObject3D;
struct GLH3DCreature;
struct GCreatureStats;
struct GMorphable;
struct GCamera;
struct GInterfaceCollisionData;
struct GPathCreator;
struct GGMenuSystem;
struct GLandAlignment;
struct GInterface;
struct GPlatoonInfo;
struct GArmyUtils;
struct GArmy;
struct GMobileStatic;
struct GVillagerInfo;
struct GStateDriven;
struct GSubState;
struct GStateStack;
struct GScript;
struct GAbodeInfo;
struct GLHScreen;
struct GTownStats;
struct GLHRefString;
struct GLH3DSceneObject;
struct GLH3DAnimPlayer;
struct GAmbientAnimal;
struct GRand;
struct GSamplePlayOptions;
struct GSiegeWeapon;
struct GVillagerInteractionManager;

struct GLHPoint {
	float GetWholeXCoords;
	float GetWholeZCoords;
	float GetWholeYCoords;
	//methods
	inline static float(__cdecl* GetRange)(void* LHPoint) = (float(__cdecl*)(void* LHPoint))(0x0044D230);
	inline static GLHPoint* (__cdecl* LHPoint)(void* LHPoint, void* NewLHPoint) = (GLHPoint * (__cdecl*)(void* LHPoint, void* NewLHPoint))(0x006E7430);
	inline static void(__thiscall* SetFromMapCoords)(void* MapCoords, void* LHPoint) = (void(__thiscall*)(void* MapCoords, void* LHPoint))(0x006E69B0);
};

struct GMapCoords {
	float GetWholeXCoords;
	float GetWholeZCoords;
	float GetWholeYCoords;
	//methods
	//getters
	inline static float(__cdecl* GetDistance)(void*, void*) = (float(__cdecl*)(void*, void*))(0x006E7360);
	inline static GLHPoint* (__stdcall* GetLHPoint)(void* GMapCoords) = (GLHPoint * (__stdcall*)(void* GMapCoords))(0x006E6120);
	inline static float* (__thiscall* GetSoundPoint)(void*, void*) = (float* (__thiscall*)(void*, void*))(0x006E6D00);
	inline static GLHPoint* (__stdcall* GetLHPointFast)(void* GMapCoords) = (GLHPoint * (__stdcall*)(void* GMapCoords))(0x006E6190);
	//setters
	inline static void(__thiscall* SetFromLHPoint)(void* GMapCoords, void* GLHPoint) = (void(__thiscall*)(void* GMapCoords, void* GLHPoint))(0x006E6790);
	inline static GMapCoords* (__thiscall* SetFRomMapCoords)(void*, void*) = (GMapCoords * (__thiscall*)(void*, void*))(0x006E67F0);
	inline static GMapCoords* (__thiscall* SetToNewMapCoords)(void* MapCoordsNew, void* MapCoords) = (GMapCoords * (__thiscall*)(void* MapCoordsNew, void* MapCoords))(0x006E7A40);
	inline static char* (__thiscall* ConvertToText)(void* MapCoords, char* Text) = (char* (__thiscall*)(void* MapCoords, char* Text))(0x006E62E0);
	//generic
	inline static GLHPoint* (__thiscall* ConvertToLHPoint)(void* MapCoords, void* GLandscape) = (GLHPoint * (__thiscall*)(void* MapCoords, void* GLandscape))(0x006E6910);
	inline static GMapCoords* (__stdcall* MapCoords)(void* LHPoint) = (GMapCoords * (__stdcall*)(void* LHPoint))(0x006E79D0);
	inline static GMapCoords* (__thiscall* ConvertLHPointToMapCoords)(void* NewCoords, void* MapCoords) = (GMapCoords * (__thiscall*)(void* NewCoords, void* MapCoords))(0x00455CF0);
	inline static GMapCoords* (__thiscall* LHPointToMapCoords)(void*, void*) = (GMapCoords * (__thiscall*)(void*, void*))(0x006E79D0);
	inline static bool(__thiscall* IsWater)(void* MapCoords) = (bool(__thiscall*)(void* MapCoords))(0x006E7A90);
	inline static bool(__cdecl* IsNavigable)(void* MapCoords) = (bool(__cdecl*)(void* MapCoords))(0x006EA310);
	inline static bool(__thiscall* InBounds)(void* MapCoords) = (bool(__thiscall*)(void* MapCoords))(0x006E7CA0);
	inline static DWORD(__thiscall* FindType)(void* MapCoords, int a2, int a3) = (DWORD(__thiscall*)(void* MapCoords, int a2, int a3))(0x006E8EF0);
	inline static GMapCoords* (__thiscall* _operator)(void* NewCoords, void* MapCoords) = (GMapCoords * (__thiscall*)(void* NewCoords, void* MapCoords))(0x006E6D90);
	inline static GMapCoords* (__thiscall* operatorJustXZ)(void* NewCoords, void* MapCoords) = (GMapCoords * (__thiscall*)(void* NewCoords, void* MapCoords))(0x006E6DB0);
	inline static GLHPoint* (__thiscall* ConvertToLHPointXZ)(void* MapCoords, void* LHPoint) = (GLHPoint * (__thiscall*)(void* MapCoords, void* LHPoint))(0x006E6980);
	inline static GObject3D* (__cdecl* FindAllObjects3D)(void* MapCoords, float Radius, int, bool) = (GObject3D * (__cdecl*)(void* MapCoords, float Radius, int, bool))(0x006EACE0);
	inline static GLHPoint* (__cdecl* GetScriptPos)(void* MapCoords, void* LHPoint) = (GLHPoint * (__cdecl*)(void* MapCoords, void* LHPoint))(0x00615FA0);
	inline static GObject* (__thiscall* FindObject)(void* MapCoords, void* a2, int a3, int a4, int a5, float Radius, int a7) = (GObject * (__thiscall*)(void* MapCoords, void* a2, int a3, int a4, int a5, float Radius, int a7))(0x006E93D0);
};

struct GHelpSystem {
	char padding1[0x1C];
	int isGamePaused;
	//DWORD IsGamePaused = 0x1C;
};

struct GPathCreator {
	char* DevPath;
	char* ProfilesPath;
	char* SavedGamePath;
	char* PicturesPath;
	char* CurrentPath;
	char* AutoSavePath;
	char NoUserPath;
	char GameRootPath;
	char PersistantPath;
	char CreatureMindPath;
	char PlayerInfoPath;
	char getProfilePath[514];
	char FormationsPath;
	char VisualEffectPath;
	char BinaryMeshPath;
	char ModelsPath;
	char TexturesPath;
	char ShadersPath;
	char PhysicsPath;

	inline static signed int(__cdecl* CheckPathExists)(LPCSTR lpFileName) = (signed int(__cdecl*)(LPCSTR lpFileName))(0x0060F860);
	inline static BOOL(*PCreateDir)(LPCSTR pszPath) = (BOOL(*)(LPCSTR pszPath))(0x0060F8E0);
	inline static int(__thiscall* PathCreator)(void* PathCreator) = (int(__thiscall*)(void* PathCreator))(0x0060FC90);
	inline static int(__thiscall* GetProfilePath)(void* PathCreator, char* ProfilePath) = (int(__thiscall*)(void* PathCreator, char* ProfilePath))(0x0060F6D0);
	inline static int(__thiscall* GetCurrentGamePath)(void* PathCreator, char* ProfilePath) = (int(__thiscall*)(void* PathCreator, char* ProfilePath))(0x0060F7F0);
	inline static int(__thiscall* GetCurrentUserPath)(void* PathCreator, char* ProfilePath) = (int(__thiscall*)(void* PathCreator, char* ProfilePath))(0x0060F6F0);
	inline static signed int(__thiscall* CheckProfilePath)(void* PathCreator) = (signed int(__thiscall*)(void* PathCreator))(0x0060FB30);
};

struct GGame {
	char padding1[16];
	int isGamePaused;
	char padding2[564 - sizeof(padding1) - sizeof(isGamePaused)];
	GHandMachine* getGHandMachine;
	char padding3[5116120 - 564 - sizeof(getGHandMachine)];
	int getCurrentLandNumber;
	char padding4[5116164 - 5116120 - sizeof(getCurrentLandNumber)];
	DWORD getGameTurn;
	char padding5[5117544 - 5116164 - sizeof(getGameTurn)];
	GHelpSystem* GHelpSystem;
	char padding13[5117596 - 5117544 - sizeof(GHelpSystem)];
	GScript* getGScript;
	char padding6[5117604 - 5117596 - sizeof(getGScript)];
	GMapCoords* GMapCoords;
	char padding7[5117840 - 5117604 - sizeof(GMapCoords)];
	int quitTheGame;
	char padding8[5118224 - 5117840 - sizeof(quitTheGame)];
	GPathCreator* GPathCreator;
	char padding9[5121504 - 5118224 - sizeof(GPathCreator)];
	int setGlobalMeleeLevel;
	int setGlobalRangedLevel;
	int setGlobalSiegeLevel;
	//DWORD IsPaused = 16;// 0x10;
	//DWORD HandMachine = 564;// 0x234;
	//DWORD GetCurrentLandNumber = 5116120;// 0x4E10D8;
	//DWORD GetGameTurn = 5116164; // 0x4E1104;
	//DWORD GetHelpSystem = 5117544;// 0x4E1668;
	//DWORD GetMapCoords = 5117604;// 0x4E16A4;
	//DWORD QuitTheGame = 5117840;// 0x4E1790;
	//DWORD GetPathCreator = 5118224;// 0x4E1910;
	//DWORD GetGlobalMeleeLevel = 5121504;// 0x4E25E0;
	//DWORD GetGlobalRangedLevel = 5121508;// 0x4E25E4;
	//DWORD GetGlobalSiegeLevel = 5121512;// 0x4E25E8;
	//methods
	//getters
	inline static GPlayer* (__thiscall* GetPlayer)(void* GGame, int PLAYER_NUMBER) = (GPlayer * (__thiscall*)(void* GGame, int PLAYER_NUMBER))(0x005F75C0);
	inline static GCamera* (__thiscall* GetCamera)(void* GGame) = (GCamera * (__thiscall*)(void* GGame))(0x005F6FC0);
	//setters
	inline static void(__thiscall* SetInitialLevelOfPlayerMeleeUnits)(void* GGame, int MeleeLevel) = (void(__thiscall*)(void* GGame, int MeleeLevel))(0x005F9FC0);
	inline static void(__thiscall* SetInitialLevelOfPlayerRangedUnits)(void* GGame, int RangeLevel) = (void(__thiscall*)(void* GGame, int RangeLevel))(0x005FA070);
	inline static void(__thiscall* SetInitialLevelOfPlayerSiegeWeapons)(void* GGame, int SiegeLevel) = (void(__thiscall*)(void* GGame, int SiegeLevel))(0x005FA120);
	inline static bool(__thiscall* SetDebugGathering)(void* GGame, bool isEnabled) = (bool(__thiscall*)(void* GGame, bool isEnabled))(0x005F7830);
	//generic
	inline static GInterface* (__thiscall* MyInterface)(void* GGame) = (GInterface * (__thiscall*)(void* GGame))(0x005F7DD0);
	inline static void(__thiscall* ForceNeedUpdateInfluence)(void* GGame) = (void(__thiscall*)(void* GGame))(0x005F7C80);
	inline static int(__thiscall* EndGame)(void* GGame) = (int(__thiscall*)(void* GGame))(0x005F8580);
	inline static int(__thiscall* EndTurn)(void* GGame) = (int(__thiscall*)(void* GGame))(0x005F8800);
	inline static signed int(__thiscall* CloseOneTimeOnly)(void* GGame) = (signed int(__thiscall*)(void* GGame))(0x005F9860);
	inline static GCreature* (__thiscall* SaveMyCreature)(void* GGame) = (GCreature * (__thiscall*)(void* GGame))(0x005F8E90);
	inline static void(__thiscall* StartPlaygroundGame)(void* GGame, const CHAR* mapName) = (void(__thiscall*)(void* GGame, const CHAR * mapName))(0x005F9F60);
	inline static signed int(__thiscall* StartGame)(void* GGame) = (signed int(__thiscall*)(void* GGame))(0x005FC130);
	inline static GInterfaceStatus* (__thiscall* MyInterfaceStatus)(void* GGame) = (GInterfaceStatus * (__thiscall*)(void* GGame))(0x005F7DF0);
	inline static int(__thiscall* DrawMemoryDataTo)(void* GGame) = (int(__thiscall*)(void* GGame))(0x005F8720);
	inline static char* (__thiscall* Do2DDraw)(void* GGame) = (char* (__thiscall*)(void* GGame))(0x005FE1F0);
	inline static signed int(__thiscall* Init)(void* GGame) = (signed int(__thiscall*)(void* GGame))(0x005FBA10);
	inline static signed int(__thiscall* InitOneTimeOnly)(void* GGame) = (signed int(__thiscall*)(void* GGame))(0x005FC4A0);
	inline static int(*DrawMemoryDataOnly)() = (int(*)())(0x005F7FE0);
	inline static int(__thiscall* ProcessGameCode)(void* GGame) = (int(__thiscall*)(void* GGame))(0x005FD900);
	inline static int(__thiscall* Loop)(void* GGame) = (int(__thiscall*)(void* GGame))(0x005FE220);
	inline static int(__thiscall* Close)(void* GGame) = (int(__thiscall*)(void* GGame))(0x005FB4B0);
	inline static void(__thiscall* ProcessTurn)(void* GGame) = (void(__thiscall*)(void* GGame))(0x005F9350);
	inline static int(__thiscall* DrawMemoryData)(void* GGame) = (int(__thiscall*)(void* GGame))(0x005F8720);
};

struct GPlayer {
	//variables
	char padding1[92];
	GAlignment* GAlignment;
	char padding2[168 - 92 - 4];
	int getTribeType;
	char padding3[188 - 168 - 4];
	int getPlayerId;
	char padding4[236 - 188 - 4];
	int gameMode;
	wchar_t* CTextUtilities;
	char padding5[320 - 240 - 4];
	int getTotalPopulation;
	char padding6[360 - 320 - 4];
	float getMana;
	char padding7[2];
	int totalTown;
	int totalPlatoon;
	int totalSoldiers;
	char padding8[113492 - 376 - 4];
	GCreature* setCreature;
	char padding9[113532 - 113492 - 4];
	GCreature* getGCreature;
	int getPlayerResearch;
	char padding10[115188 - 113536 - 4];
	int getCurrency;
	char padding11[115200 - 115188 - 4];
	GTown* getGTown;
	char padding12[115212 - 115200 - 4];
	int getCurrencyGained;

	//methods
	//getters
	inline static float(__thiscall* GetManaCap)(void* GPlayer) = (float(__thiscall*)(void* GPlayer))(0x005B87E0);
	inline static float(__thiscall* GetMana)(void* GPlayer) = (float(__thiscall*)(void* GPlayer))(0x005B6E30);
	inline static float(__thiscall* GetAlignmentValue)(void* GPlayer) = (float(__thiscall*)(void* GPlayer))(0x005B7340);
	inline static int(__thiscall* GetPlayerNumber)(void* Player) = (int(__thiscall*)(void* Player))(0x005B6930);
	inline static GHandMachine* (__cdecl* GetRenderHand)() = (GHandMachine * (__cdecl*)())(0x005B6B30);
	inline static unsigned int(__thiscall* GetPlayerColour)(void* GPlayer) = (unsigned int(__thiscall*)(void* GPlayer))(0x005B73E0);
	inline static void(__thiscall* AlignmentSwoopAllOwnedTowns)(void* Player) = (void(__thiscall*)(void* Player))(0x005B7880);
	inline static int(__thiscall* GetTribeType)(void* GPlayer) = (int(__thiscall*)(void* GPlayer))(0x005B7600);
	inline static int(__thiscall* GetCurrency)(void* GPlayer, int) = (int(__thiscall*)(void* GPlayer, int))(0x005BA7C0);
	inline static GTown* (__thiscall* GetNearestTown)(void* GPlayer) = (GTown * (__thiscall*)(void* GPlayer))(0x005B9010);
	inline static GInterface* (__thiscall* GetRealInterface)(void* GPlayer, int PLAYER_NUMBER) = (GInterface * (__thiscall*)(void* GPlayer, int PLAYER_NUMBER))(0x005B7220);
	inline static GInterfaceStatus* (__thiscall* GetNextInterfaceStatus)(void* GPlayer, void* GInterfaceStatus) = (GInterfaceStatus * (__thiscall*)(void* GPlayer, void* GInterfaceStatus))(0x005B9C90);
	//setters
	inline static int(__thiscall* SetTribeType)(void* GPlayer, int TRIBE_INFO) = (int(__thiscall*)(void* GPlayer, int TRIBE_INFO))(0x005B7610);
	inline static void(__thiscall* SetMana)(void* GPlayer, float amount) = (void(__thiscall*)(void* GPlayer, float amount))(0x005B8830);
	inline static int(__thiscall* SetCreature)(void* GPlayer, GCreature* GCreature) = (int(__thiscall*)(void* GPlayer, GCreature * GCreature))(0x005B90D0);
	//generic
	inline static void(__thiscall* Init)(void* GPlayer, int GameMode, int PlayerID, wchar_t* Text, int PLAYER_NUMBER) = (void(__thiscall*)(void* GPlayer, int GameMode, int PlayerID, wchar_t* Text, int PLAYER_NUMBER))(0x005B7750);
	inline static void(__thiscall* Process)(void* GPlayer) = (void(__thiscall*)(void* GPlayer))(0x005B94F0);
	inline static int(__thiscall* RemoveFromCurrency)(void* GPlayer, int Amount, int SameAmount) = (int(__thiscall*)(void* GPlayer, int Amount, int SameAmount))(0x005BAE00);
	inline static void(__thiscall* AddToCurrency)(void* GPlayer, int, int) = (void(__thiscall*)(void* GPlayer, int, int))(0x005BAD50);
	inline static bool(__thiscall* IsNeutral)(void* GPlayer) = (bool(__thiscall*)(void* GPlayer))(0x005B6B60);
	inline static int(__cdecl* AdjustCurrency)(int, int) = (int(__cdecl*)(int, int))(0x00569300);
	inline static void(__cdecl* GPlayer__ProcessPlayers)() = (void(__cdecl*)())(0x005B9C90);
};

struct GTownStatus {
	char padding1[4];
	char padding2[4];
	char padding3[4];
	char padding4[4];
	char padding5[4];
	GPlayer* getPrevOwner;
	GPlayer* getOwner;
	//DWORD GetPrevOwner = 24;
	//DWORD GetOwner = 28;

	inline static GPlayer* (__thiscall* GetOwner)(void* TownStatus) = (GPlayer * (__thiscall*)(void* TownStatus))(0x0079CA60);

};

struct GTown {
	char padding1[16];
	GMapCoords GMapCoords;
	char padding2[64 - sizeof(GMapCoords) - sizeof(padding1)];
	DWORD getInfo;
	char padding3[452 - 64 - sizeof(getInfo)];
	GTownJobManager* GTownJobManager;
	char padding4[984 - 452 - sizeof(GTownJobManager)];
	int getTownId;
	int getTribeType;
	char padding5[1028 - 988 - sizeof(getTribeType)];
	GTownImpressiveness* GTownImpressiveness;
	char padding6[1080 - 1028 - sizeof(GTownImpressiveness)];
	float getImpressiveness;
	char padding7[1100 - 1080 - sizeof(getImpressiveness)];
	int getAbodeAmount;
	char padding8[1116 - 1100 - sizeof(getAbodeAmount)];
	float getFinalImpressiveness;
	char padding9[1184 - 1116 - sizeof(getFinalImpressiveness)];
	int getTotalSoldiers;
	char padding10[1192 - 1184 - sizeof(getTotalSoldiers)];
	DWORD isMinorSettlement;
	char padding20[1220 - 1192 - sizeof(isMinorSettlement)];
	GTownStats* getTownStats;
	char padding11[1232 - 1220 - sizeof(getTownStats)];
	int getTotalEmptyVillagers;
	char padding12[2208 - 1232 - sizeof(getTotalEmptyVillagers)];
	int getNumberOfRecruitsNeeded;
	GTownStatus GTownStatus;
	char padding13[2320 - 2212 - sizeof(GTownStatus)];
	GArmoury* GArmoury;
	int getNumberOfArmouries;
	char padding14[2360 - 2324 - sizeof(getNumberOfArmouries)];
	GWorkShop* GWorkshop;
	char padding15[2456 - 2360 - sizeof(GWorkshop)];
	GAbode* getGAbode;
	int getNumberOfAbode;
	GTown* getNextTown;
	GVillager* getGVillager;
	char padding16[2624 - 2468 - sizeof(getGVillager)];
	GTownCenter* getGTownCenter;
	char padding17[4100 - 2624 - sizeof(getGTownCenter)];
	bool isMigrating;
	char padding18[4120 - 4100 - (int)sizeof(isMigrating)];
	char getTechLevel;
	char padding19[4380 - 4120 - sizeof(getTechLevel)];

	//DWORD GetMapCoords = 16;  //lea
	//DWORD GetInfo = 64;
	//DWORD GetTownJobManager = 452; //lea
	//DWORD GetTownID = 984; //0x3D8;
	//DWORD GetTribeType = 988; //0x3DC;
	//DWORD GetTownImpressiveness = 1028; //lea
	//DWORD GetImpressiveness = 1080;
	//DWORD GetAbodeAmount = 1100;
	//DWORD GetFinalImpressiveness = 1116;
	//DWORD GetTotalWarriors = 1184;
	//DWORD IsMinorSettlement = 1192;
	//DWORD GTownStats = 1220 0x4C4; //lea
	//DWORD GetTotalEmptyVillagers = 1232;
	//DWORD GetNumberRecruitsNeeded = 2208;
	//DWORD GetTownStatus = 2212;// 0x8A4;
	//DWORD GetArmoury = 2320;
	//DWORD HasArmoury = 2324; //0x914
	//DWORD GetWorkShop = 2360; // 0x938;
	//DWORD GetAbode = 2456;
	//DWORD NextTown = 2464; //0x9A0;
	//DWORD GetVillager = 2468;
	//DWORD GetTownCenter = 2624; //0x0A40;
	//DWORD IsMigrating = 4100;
	//DWORD GetTechLevel = 4120; //0x1018;
	//DWORD GetGSamplePlayOption = 4380;
	//DWORD Unk1 = 0x111C;
	//DWORD GetGameTurn = 0x4A4;
	//DWORD TotalMalePopulation = 0x4D4;
	//DWORD TotalFemalePopulation = 0x4CC;
	//DWORD GetInfluenceConvexHull = 0x448;
	//methods
	//getters
	inline static GTown* (__thiscall* RemoveStructureFromTown)(void* GTown, void* MultimapFixed) = (GTown * (__thiscall*)(void* GTown, void* MultimapFixed))(0x00780760);
	inline static GTown* (__thiscall* AddStructureToTown)(void* GTown, void* MultimapFixed) = (GTown * (__thiscall*)(void* GTown, void* MultimapFixed))(0x007806B0);
	inline static GAbode* (__thiscall* AddAbodeToTownStats)(void* GTown, void* MultimapFixed) = (GAbode * (__thiscall*)(void* GTown, void* MultimapFixed))(0x00777710);
	inline static GAbode* (__thiscall* GetBestCreche)(void* GTown, void* GVillager) = (GAbode * (__thiscall*)(void* GTown, void* GVillager))(0x0077B410);
	inline static GTownCenter* (__thiscall* GetTownCentre)(void* GTown) = (GTownCenter * (__thiscall*)(void* GTown))(0x00778310);
	inline static int(__thiscall* GetDefaultTechLevel)(void* GTown) = (int(__thiscall*)(void* GTown))(0x007770C0);
	inline static bool(__thiscall* GetPositionAroundTownCentre)(void* GTown, void* GMapCoords) = (bool(__thiscall*)(void* GTown, void* GMapCoords))(0x0077FF60);
	inline static GAbode* (__thiscall* GetRandomAbode)(void* GTown, int Case) = (GAbode * (__thiscall*)(void* GTown, int Case))(0x00779A20);
	inline static int(__thiscall* GetNumVillagersAvailableForRecruitment)(void* GTown) = (int(__thiscall*)(void* GTown))(0x0077D1E0);
	//setters
	inline static GTownCenter* (__thiscall* SetTownCentre)(void* GTown, void* GTownCenter) = (GTownCenter * (__thiscall*)(void* GTown, void* GTownCenter))(0x0077C810);
	inline static int(__thiscall* SetTownTechLevel)(void* GTown, int TECH_LEVEL) = (int(__thiscall*)(void* GTown, int TECH_LEVEL))(0x0077C160);
	//generic
	inline static bool(__thiscall* AddVillagerToTown)(void* GTown, void* GVillager) = (bool(__thiscall*)(void* GTown, void* GVillager))(0x0077D330);
	inline static float(__thiscall* CalculateStoredResource)(void* GTown, int ResourceAmount) = (float(__thiscall*)(void* GTown, int ResourceAmount))(0x007967A0);
	inline static bool(__thiscall* HasValidArmouryForType)(void* GTown, int ARMY_UNIT_TYPE) = (bool(__thiscall*)(void* GTown, int ARMY_UNIT_TYPE))(0x0077D0F0);
	inline static void(__thiscall* AddPlatoon)(void* GTow, void* GPlatoon) = (void(__thiscall*)(void* GTow, void* GPlatoon))(0x0077C660);
	inline static GVillager* (__thiscall* CreateVillagerInTownWithSex)(void* GTow, int artefactnum) = (GVillager * (__thiscall*)(void* GTow, int artefactnum))(0x00780240);
	inline static void(__thiscall* CreateCatapultInTown)(void* GTow, int XpLevel) = (void(__thiscall*)(void* GTow, int XpLevel))(0x00780360);
	inline static GPlatoon* (__thiscall* CreatePlatoonInTownWithType)(void* GTow, int ARMY_UNIT_TYPE) = (GPlatoon * (__thiscall*)(void* GTow, int ARMY_UNIT_TYPE))(0x007802E0);
	inline static void(__thiscall* TriggerAlignmentSwoop)(void* GTow) = (void(__thiscall*)(void* GTow))(0x0077FD40);
	inline static void(__thiscall* RecreateAllArmouryFlags)(void* GTow) = (void(__thiscall*)(void* GTow))(0x0077D1B0);
	inline static bool(__thiscall* IsAbleToRecruitPlatoonOfTypeAndSize)(void* GTow, int ARMY_UNIT_TYPE, int Check, unsigned int VillagerAmount) = (bool(__thiscall*)(void* GTow, int ARMY_UNIT_TYPE, int Check, unsigned int VillagerAmount))(0x007803C0);
	inline static GPlayer* (__thiscall* AddTownToPlayer)(void* GTown, void* GPlayer) = (GPlayer * (__thiscall*)(void* GTown, void* GPlayer))(0x00780AD0);
	inline static bool(__cdecl* FindClearArea)(void* GMapCoords, void* GUtils, float, float, float, void*, int, int, int, int, int) = (bool(__cdecl*)(void* GMapCoords, void* GUtils, float, float, float, void*, int, int, int, int, int))(0x0077FC00);
	inline static void(__thiscall* ResolveLoad)(void* GTown) = (void(__thiscall*)(void* GTown))(0x00776EF0);
	inline static bool(__thiscall* IsAbleToRecruitSiegeWeaponOfType)(void* GTown, void* ArmyUtils, bool Case) = (bool(__thiscall*)(void* GTown, void* ArmyUtils, bool Case))(0x00780480);
	inline static GTown* (__fastcall* Process)(void* GTown) = (GTown * (__fastcall*)(void* GTown))(0x00799110);
	inline static GTown* (__thiscall* FindAbodeNumber)(void* GTown, int ABODE_INFO, float MaxBuilt, float MinBuilt, int LookForScript) = (GTown * (__thiscall*)(void* GTown, int ABODE_INFO, float MaxBuilt, float MinBuilt, int LookForScript))(0x0077B590);
};

struct GTownCenter {
	char padding1[20];
	GPlayer* GPlayer;
	char padding3[64 - 20 - sizeof(GPlayer)];
	GAbode* GAbode;
	char padding4[88 - 64 - sizeof(GAbode)];
	GObject3D* GObject3D;
	char padding5[233 - 88 - sizeof(GObject3D)];
	char getDefaultTechLevel;
	char getTechLevel;
	char padding6[448 - 234 - sizeof(getTechLevel)];
	GTown* GTown;
	char padding7[564 - 448 - sizeof(GTown)];
	DWORD isMinorSettlement;
	char padding8[592 - 564 - sizeof(isMinorSettlement)];
	int getPlayerId;
	char padding9[624 - 592 - sizeof(getPlayerId)];
	int getTribeType;
	char padding10[636 - 624 - sizeof(getTribeType)];
	GRoad* GRoad;
	char padding11[660 - 636 - sizeof(GRoad)];
	DWORD getMigrationArrow;
	char padding12[668 - 660 - sizeof(getMigrationArrow)];
	GVisualEffect* GVisualEffects;
	GVisualEffect* getTownCenterVisual;
	char padding13[680 - 672 - sizeof(getTownCenterVisual)];
	GMicroclimate* GMicroclimate;
	/*DWORD GetPlayer	= 20;
	DWORD SetMesh = 64;
	DWORD GetAbode = 64;
	DWORD GetObject3D = 88;
	DWORD GetDefaultTechLevel = 233;
	DWORD GetTechLevel = 234;
	DWORD GetTown = 448;
	DWORD IsMinorSettlement = 564;
	DWORD Unk1 = 588;
	DWORD PlayerId = 592;
	DWORD GetLeadingPlayer = 592;
	DWORD GetTribeType	= 624;
	DWORD GetRoadAround = 636;
	DWORD GetMigrationArrow = 660;
	DWORD GetVisualEffect = 668;
	DWORD TownCenterVisual	= 672;
	DWORD GetMicroClimate	= 680;*/

	inline static char(__thiscall* SetToTechLevel)(void* TownCentre, bool Captured) = (char(__thiscall*)(void* TownCentre, bool Captured))(0x0078A2A0);
	inline static int(__thiscall* ResolveLoad)(void* TownCentre) = (int(__thiscall*)(void* TownCentre))(0x007894D0);
	inline static void(__thiscall* TakeOverByAggressivePlayer)(void* TownCentre, void* GPlayer) = (void(__thiscall*)(void* TownCentre, void* GPlayer))(0x0078B110);
	inline static unsigned __int8(__thiscall* UpdateBeamColour)(void* _this) = (unsigned __int8(__thiscall*)(void* _this))(0x007898E0);
	inline static signed int(__thiscall* Process)(void* TownCentre) = (signed int(__thiscall*)(void* TownCentre))(0x0078C770);
	inline static void(__thiscall* UpdateBeamAlpha)(void* _this) = (void(__thiscall*)(void* _this))(0x00789960);
	inline static GTownCenter* (__cdecl* Create)(void* TownCentre, void* MapCoords, int ABODE_INFO, void* Town, float a5, int a6, char a7, int TownCenterType) = (GTownCenter * (__cdecl*)(void* TownCentre, void* MapCoords, int ABODE_INFO, void* Town, float a5, int a6, char a7, int TownCenterType))(0x0078A730);
	inline static int(__thiscall* Init)(void* TownCentre) = (int(__thiscall*)(void* TownCentre))(0x00789160);
	inline static double(__fastcall* CreateTotemIfNecessary)(void* TownCentre) = (double(__fastcall*)(void* TownCentre))(0x00789D70);
	inline static double(__fastcall* MakeFunctional)(void* TownCentre) = (double(__fastcall*)(void* TownCentre))(0x0078A080);
	inline static void(__fastcall* MakeFunctionalByFakeAbode)(void* TownCentre) = (void(__fastcall*)(void* TownCentre))(0x008112E0);
	inline static int(__thiscall* Draw)(void* TownCentre) = (int(__thiscall*)(void* TownCentre))(0x005F27C0);
	inline static DWORD(__thiscall* TownCentre)(void* Operator, void* TownCentre, void* MapCoords, int ABODE_INFO, void* Town, float a5, int a6, char a7)
		= (DWORD(__thiscall*)(void* Operator, void* TownCentre, void* MapCoords, int ABODE_INFO, void* Town, float a5, int a6, char a7))(0x0078A690);

};

struct GTownStats {
	inline static int(__thiscall* Add)(void*, GAbode*) = (int(__thiscall*)(void*, GAbode*))(0x00841560);
};

struct GTownJobManager {
	inline static int(__thiscall* WhatPhaseAmIIn)(void*, void* villager, int Case) = (int(__thiscall*)(void*, void* villager, int Case))(0x00791A00);
};

struct GTownImpressiveness {
	char padding1[52];
	int setImpressiveness;
	DWORD isOverWritten;
	/*DWORD SetImpressiveness = 52;
	DWORD IsOverWritten = 56;*/
};

struct GAlignment {
	char padding1;
	char padding2[495];
	float getAlignment;
};

struct GVisualEffect {
	char padding1[10];
	DWORD setLife;
	char padding2[248 - sizeof(padding1) - sizeof(setLife)];
	DWORD setColour;
	/*DWORD SetColour = 248;
	DWORD SetHealth	= 16;
	DWORD SetLife = 16;*/
	//methods
	inline static int(__thiscall* ToBeDeleted)(void* GVisualEffect) = (int(__thiscall*)(void* GVisualEffect))(0x007D36A0);
	inline static GVisualEffect* (__cdecl* Create)(int VISUAL_EFFECT_INFO, bool cCase) = (GVisualEffect * (__cdecl*)(int VISUAL_EFFECT_INFO, bool cCase))(0x007D2EC0);
	inline static GVisualEffect* (__cdecl* Create_2)(int a1) = (GVisualEffect * (__cdecl*)(int a1))(0x007D3000);
	inline static GVisualEffect* (__thiscall* SetColour)(GVisualEffect** VisualEffect, unsigned int* COLOUR_CODE, int* Duration) = (GVisualEffect * (__thiscall*)(GVisualEffect * *VisualEffect, unsigned int* COLOUR_CODE, int* Duration))(0x0040B770);
	inline static GVisualEffect* (__cdecl* CreateRunningChar)(const char* VISUAL_EFFECT_NAME) = (GVisualEffect * (__cdecl*)(const char* VISUAL_EFFECT_NAME))(0x007D3080);
	inline static GVisualEffect* (__cdecl* CreateRunningInt)(int VISUAL_EFFECT_TYPE) = (GVisualEffect * (__cdecl*)(int VISUAL_EFFECT_TYPE))(0x007D3020);
	inline static GVisualEffect* (__cdecl* StartAutoVisual)(int VISUAL_EFFECT_TYPE, GVisualEffect** Object) = (GVisualEffect * (__cdecl*)(int VISUAL_EFFECT_TYPE, GVisualEffect * *Object))(0x007D30F0);
	inline static GVisualEffect* (__cdecl* RequestPlacedRunning)(int VISUAL_EFFECT_TYPE, void* LHPoint, int SCALE, float DURATION) = (GVisualEffect * (__cdecl*)(int VISUAL_EFFECT_TYPE, void* LHPoint, int SCALE, float DURATION))(0x007D3C20);
	inline static GVisualEffect* (__cdecl* RequestPlacedRunningChar2)(const char* VISUAL_EFFECT_INFO, void* GLHPoint, float Scale, float Duration) = (GVisualEffect * (__cdecl*)(const char* VISUAL_EFFECT_INFO, void* GLHPoint, float Scale, float Duration))(0x007D3BE0);
};

struct GPlatoon {
	char padding1[6];
	DWORD getGameThingIsAvailable;
	char padding2[2];
	int getFormationType; //FORMATION_INFO
	GPlayer* GPlayer;
	char padding3[32 - 20 - 4];
	int getTotalSize;
	char padding4[66 - 32 - 4];
	bool isHandOverPlatoon;
	char padding5[72 - 66 - 4];
	GArmyFlag* GArmyFlag;
	DWORD getLeader;
	GPlatoonActionManager* GPlatoonActionManager;
	char padding6[104 - 80 - 4];
	GFormationMovement* getGFormationMovement;
	GVisualBase* GVisualBase;
	char padding7[148 - 108 - 4];
	DWORD getGBWMusicController;
	DWORD getGAudioSFX;
	char padding8[172 - 152 - 4];
	int isOnTheWall;
	char padding9[188 - 172 - 4];
	DWORD getHotkeyNumber;
	char padding10[564 - 188 - 4];
	GFormationAgentContainer* GFormationAgentContainer;
	char padding11[580 - 564 - 4];
	int getFormation;
	DWORD getMenuControl;
	GPlatoonStats* GPlatoonStats;
	char padding12[596 - 588 - 4];
	int getPlatoonType;
	char padding13[628 - 596 - 4];
	int getPlatoonInfoEnum;			//PLATOON_INFO_ENUM
	char padding14[648 - 628 - 4];
	DWORD IsPointLightActive;
	char padding15[656 - 648 - 4];
	GPlatoon* findNext;
	/*DWORD GetGameThingIsAvailable = 10;
	DWORD GetFormationType = 16;
	DWORD GetAgent = 16;
	DWORD GetPlayer = 20;
	DWORD GetTotalSize = 32;
	DWORD IsHandOverPlatoon = 66;
	DWORD GetArmyFlag = 72;
	DWORD GetLeader = 76;
	DWORD "ActionManager = 80;
	DWORD GetFormationMovement = 104;
	DWORD GetVisualBase = 108;
	DWORD GetGBWMusicController = 148;
	DWORD GetGAudioSFX = 152;
	DWORD IsOnTheWall = 172;
	DWORD GetHotkeyNumber = 188;
	DWORD GetFormationAgentContainer = 564;
	DWORD GetFormation = 580;
	DWORD GetMenuControl = 584;
	DWORD GetPlatoonStats = 588;
	DWORD GetPlatoonType = 596;
	DWORD GetBalanceType = 628;
	DWORD IsPointLightActive = 648;
	DWORD FindNext = 656;*/
	//methods
	//getters
	inline static int(__thiscall* GetTribeType)(void* GPlatoon) = (int(__thiscall*)(void* GPlatoon))(0x00423110);
	inline static GFormationMovement* (__thiscall* GetMyMovement)(void* GPlatoon) = (GFormationMovement * (__thiscall*)(void* GPlatoon))(0x00420F20);
	inline static GGameThingWithPos* (__thiscall* GetMyAgentContainer)(void* GPlatoon) = (GGameThingWithPos * (__thiscall*)(void* GPlatoon))(0x00421190);
	inline static int(__thiscall* GetSize)(void* GPlatoon) = (int(__thiscall*)(void* GPlatoon))(0x00423190);
	inline static int(__thiscall* GetPlatoonInfoEnum)(void* GPlatoon) = (int(__thiscall*)(void* GPlatoon))(0x004230E0);
	//setters
	inline static bool(__thiscall* SetConsumesFood)(void* GPlatoon, bool isEnabled) = (bool(__thiscall*)(void* GPlatoon, bool isEnabled))(0x004221B0);
	inline static int(__thiscall* SetAllowedToEnterAtEase)(void* GPlatoon, bool isEnabled) = (int(__thiscall*)(void* GPlatoon, bool isEnabled))(0x00421500);
	inline static int(__thiscall* SetMergeable)(void* GPlatoon, bool isEnabled) = (int(__thiscall*)(void* GPlatoon, bool isEnabled))(0x00421090);
	inline static void(__thiscall* SetMyFormationToDefault)(void* GPlatoon, int FORMATION_TYPE) = (void(__thiscall*)(void* GPlatoon, int FORMATION_TYPE))(0x00424B20);
	inline static void(__thiscall* SetPositionImmediately)(void* GPlatoon, void* GMapCoords) = (void(__thiscall*)(void* GPlatoon, void* GMapCoords))(0x00427C90);
	inline static int(__thiscall* SetPlayer)(void* GPlatoon, void* GPlayer) = (int(__thiscall*)(void* GPlatoon, void* GPlayer))(0x00420A70);
	inline static int(__thiscall* SetTown)(void* GPlatoon, void* GTown) = (int(__thiscall*)(void* GPlatoon, void* GTown))(0x00427D50);
	//generic
	inline static GPlatoon* (__thiscall* ResolveLoad)(void* GPlatoon) = (GPlatoon * (__thiscall*)(void* GPlatoon))(0x00426460);
	inline static GPlatoon* (__thiscall* Platoon__Process)(void* GPlatoon) = (GPlatoon * (__thiscall*)(void* GPlatoon))(0x0042D1E0);
	inline static int(__thiscall* EnableDisband)(void* GPlatoon, bool isEnabled) = (int(__thiscall*)(void* GPlatoon, bool isEnabled))(0x004227B0);
	inline static bool(__thiscall* EndAttackRadiusEffect)(void* GVisualEffect) = (bool(__thiscall*)(void* GVisualEffect))(0x007DDEE0);
	inline static float(__thiscall* UpdateAttackRadiusEffect)(void* GPlatoon) = (float(__thiscall*)(void* GPlatoon))(0x0042A6A0);
	inline static bool(__thiscall* IsMeleeType)(void* GPlatoon) = (bool(__thiscall*)(void* GPlatoon))(0x00424BC0);
	inline static int(__thiscall* StopMovement)(void* GPlatoon) = (int(__thiscall*)(void* GPlatoon))(0x0042B1A0);
	inline static GPlatoon* (__cdecl* Create)(void* GMapCoords, int TRIBE_INFO, int ArmyThis) = (GPlatoon * (__cdecl*)(void* GMapCoords, int TRIBE_INFO, int ArmyThis))(0x0042C850);
	inline static void(__thiscall* RemoveAgent)(void* GPlatoon, void* GGameThingWithPos) = (void(__thiscall*)(void* GPlatoon, void* GGameThingWithPos))(0x004245F0);
	inline static int(__thiscall* FillPlatoonWithAgents)(void* GPlatoon, void* GTown, void* GPlayer) = (int(__thiscall*)(void* GPlatoon, void* GTown, void* GPlayer))(0x00424660);
	inline static int(__thiscall* InitMovement)(void* GPlatoon) = (int(__thiscall*)(void* GPlatoon))(0x00426500);
};

struct GPlatoonInfo {

	inline static int(__cdecl* GetInfoEnumFromTribeAndType)(int TRIBE_INFO, int ARMY_UNIT_TYPE) = (int(__cdecl*)(int TRIBE_INFO, int ARMY_UNIT_TYPE))(0x00420870);
};

struct GArmyUtils {

	inline static long double(__cdecl* GetAmountOfResourceForPlatoonOfSize)(int ResourceAmount, int PlatoonInfo, int PlatoonSize) = (long double(__cdecl*)(int ResourceAmount, int PlatoonInfo, int PlatoonSize))(0x0040E270);
	inline static GPlatoon* (__cdecl* CreateSiegeWeapon)(void* MapCoords, float SiegeLevel, void* GPlayer, void* Town) = (GPlatoon * (__cdecl*)(void* MapCoords, float SiegeLevel, void* GPlayer, void* Town))(0x0040E350);
	inline static GPlatoon* (__cdecl* CreateUsefulPlatoon)(void* MapCoords, int PLATOON_INFO, int TRIBE_INFO, int Size, void* Town) = (GPlatoon * (__cdecl*)(void* MapCoords, int PLATOON_INFO, int TRIBE_INFO, int Size, void* Town))(0x0040DCE0);
	inline static float(__cdecl* GetAmountOfResourceForSiegeWeapon)(int DesiredAmount, void* ArmyUtils) = (float(__cdecl*)(int DesiredAmount, void* ArmyUtils))(0x0040E420);
	inline static int(__cdecl* GetNumVillagersForSiegeWeaponRecruitment)(void* ArmyUtils) = (int(__cdecl*)(void* ArmyUtils))(0x0040E480);
	inline static int(__thiscall* GetNumVillagersInTownArmy)(void* GTown, int DefaultSize) = (int(__thiscall*)(void* GTown, int DefaultSize))(0x004018C0);
};

struct GArmy {

	inline static int(__stdcall* Create)() = (int(__stdcall*)())(0x00401DC0);
};


struct GPlatoonStats {
	char padding1[20];
	int getNumberOfAgentsMarching;
	//DWORD GetNumberOfAgentsMarching = 0x18;
};

struct GFormationMovement {
	char padding1[56];
	DWORD getAgentContainer;
	char padding2[120 - 60 - 4];
	int getFormation;
	/*DWORD GetAgentContainer = 60;
	DWORD GetFormation = 120;
	DWORD GetDesiredPosFlag = 452;*/
};

struct GFormationAgentContainer {
	char padding1[16 - 4];
	DWORD GetGameThing;
	char padding2[32 - 16 - 4];
	int getSize;
	//DWORD GetSize = 32;
	//DWORD GetGameThing = 16; //lea
};


struct GGAudioObjectAtmos {
	char padding1[4];
	DWORD setObject;
	char padding2[148 - sizeof(setObject) - sizeof(padding1)];
	int setGain;
	char padding3[164 - 148 - sizeof(setGain)];
	bool setEnabled;
	//DWORD SetGain = 148; // 0x94;
	//DWORD SetEnabled = 164;// 0x0A4;
	//DWORD SetObject = 4; // 0x4;
};

struct GVisualBase {
	char padding1[9];
	int isHandOver;
	//DWORD IsHandOver = 13;
};

struct GInterfaceStatus {
	char padding1[76];
	DWORD getLastSpellCast;
	char padding2[84 - sizeof(getLastSpellCast) - sizeof(padding1)];
	DWORD getLastSpellCastSize;
	char padding4[100 - 84 - sizeof(getLastSpellCastSize)];
	DWORD getLastMiracleCast;
	DWORD getLastMiracleCastTurn;
	char padding5[368 - 104 - sizeof(getLastMiracleCastTurn)];
	GObject* getLastRemovedObject;
	//DWORD GetLastSpellCast = 76;// 0x4C;
	//DWORD GetLastSpellCastSize = 84;// 0x54;
	//DWORD GetLastMiracleCast = 100;// 0x64;
	//DWORD GetLastMiracleCastTurn = 104;// 0x68; //lea
	//DWORD GetlastRemovedObjFromHand = 368;// 0x170;
	//DWORD GetGLeashStatus = 392;// 0x188;

	inline static DWORD(__thiscall* PlaceObjectInMagicHand)(void* status, DWORD*) = (DWORD(__thiscall*)(void* status, DWORD*))(0x00663940);
	inline static GPlayer* (__thiscall* GetPlayer)(void*) = (GPlayer * (__thiscall*)(void*))(0x00663140);
};

struct GInterface {
	char padding1[108];
	DWORD clearData;
	DWORD getLockTurn;
	char padding11[144 - sizeof(padding1) - sizeof(clearData) - sizeof(getLockTurn)];
	DWORD getActionState;
	char padding2[228 - 144 - sizeof(getActionState)];
	GLHPoint* GLHPointPtr;
	GLHPoint GLHPointPos;
	char padding3[268 - 232 - sizeof(GLHPointPos)];
	DWORD getVisualBase;
	GLHPoint* getWristPos;
	char padding4[292 - 272 - sizeof(getWristPos)];
	DWORD getObjectGlower;
	char padding5[560 - 292 - sizeof(getObjectGlower)];
	GInterfaceStatus* GInterfaceStatus;
	GHandMachine* getGHandMachine;
	char padding6[592 - 564 - sizeof(getGHandMachine)];
	GInterfaceCollisionData* getGInterfaceCollisionData;
	char padding7[820 - 592 - sizeof(getGInterfaceCollisionData)];
	int clearRClick;
	int clearRClickedObj;
	char padding8[836 - 824 - sizeof(clearRClickedObj)];
	int clearLClick;
	int clearLClickedObj;
	//DWORD ClearData = 108;// 0x6C;
	//DWORD GetLockTurn = 112;// 0x70; //lea
	//DWORD GetActionState = 144;// 0x90;
	//DWORD GetLHPoint = 228;//0x0E4;
	//DWORD GetLHPointPos = 232;// 0x0E8; //lea
	//DWORD GetVisualBase = 268;// 0x10C;
	//DWORD GetWristPos = 272;// 0x110; //lea
	//DWORD GetObjectGlower = 292;// 0x124;
	//DWORD GetGInterfaceStatus = 560;// 0x230;
	//DWORD GetHandMachine = 564;// 0x234;
	//DWORD GetGInterfaceCollisionData = 592;// 0x250; //lea
	//DWORD ClearRClick = 820;// 0x334;
	//DWORD ClearRClickedObj = 824;// 0x338;
	//DWORD ClearLClick = 836;// 0x344;
	//DWORD ClearLClickedObj = 840;// 0x348;
	//methods
	inline static DWORD_PTR(__thiscall* GInterfaceCollisionData__GetNearbyObjects)(GInterface* GInterface) = (DWORD_PTR(__thiscall*)(GInterface * GInterface))(0x0066F480);
	inline static void(__thiscall* UpdateWristVisual)(GInterface* GInterface) = (void(__thiscall*)(GInterface * GInterface))(0x006575F0);
	inline static void(__thiscall* ProcessRenderHand)(GInterface* GInterface) = (void(__thiscall*)(GInterface * GInterface))(0x00656150);
	inline static void(__thiscall* StartWristVisual)(GInterface* GInterface) = (void(__thiscall*)(GInterface * GInterface))(0x006591F0);
	inline static void(__thiscall* SetRClickedObject)(GInterface* GInterface, void* gameObject) = (void(__thiscall*)(GInterface * GInterface, void* gameObject))(0x0065AEC0);
	inline static DWORD_PTR(__thiscall* GetLastLClickedObject)(GInterface* GInterface) = (DWORD_PTR(__thiscall*)(GInterface * GInterface))(0x00657000);
	inline static DWORD_PTR(__thiscall* GetLastRClickedObject)(GInterface* GInterface) = (DWORD_PTR(__thiscall*)(GInterface * GInterface))(0x00656FF0);
	inline static GInterface* (__thiscall* Init)(GInterface* GInterface, int PlayerID) = (GInterface * (__thiscall*)(GInterface * GInterface, int PlayerID))(0x00657390);
	inline static GTown* (__thiscall* GetTownUnderHand)(void* GInterface) = (GTown * (__thiscall*)(void* GInterface))(0x0065FC20);
	inline static GInterface* (__thiscall* _GInterface)(GInterface* GInterface) = (GInterface * (__thiscall*)(GInterface * GInterface))(0x006594B0);
};

struct GInterfaceCollisionData {
	char padding1[84];
	DWORD_PTR getObjectA;
	char padding2[592 - 84 - sizeof(getObjectA)];
	DWORD_PTR getCollide;
	//DWORD GetCollide = 592;// 0x250;
	//DWORD GetObjectA = 84;// 0x54;
	//methods
	inline static GObject* (__thiscall* GetRLObject)(void*) = (GObject * (__thiscall*)(void*))(0x0066F5D0);
	inline static GObject* (__thiscall* GetObjectA)(void* GInterfaceCollisionData) = (GObject * (__thiscall*)(void* GInterfaceCollisionData))(0x0066F420);
	inline static GLHPoint* (__thiscall* GetCameraPos)(void* GInterfaceCollisionData) = (GLHPoint * (__thiscall*)(void* GInterfaceCollisionData))(0x0066F4A0);
	inline static DWORD_PTR(__thiscall* GetCurrentCoreData)(GInterface* GInterface) = (DWORD_PTR(__thiscall*)(GInterface * GInterface))(0x0066F650);
	inline static  GLHPoint* (__thiscall* GetRLFocusPosition)(GInterface* GInterface) = (GLHPoint * (__thiscall*)(GInterface * GInterface))(0x0066F560);
};

struct GWorkShop {
	char padding1[564];
	GWorkShop* getNext;
	GArmyFlag* setFlag;
	//DWORD GetNext = 564;// 0x234;
	//DWORD SetFlag = 568;// 0x238;
	inline static void(__thiscall* RecreateFlags)(void* WorkShop) = (void(__thiscall*)(void* WorkShop))(0x00832000);
	inline static GLHPoint* (__thiscall* GetSiegeWeaponFlagPosition)(void* WorkShop, void* SiegeWeaponFlag) = (GLHPoint * (__thiscall*)(void* WorkShop, void* SiegeWeaponFlag))(0x00831BE0);
};

struct GArmoury {
	char padding1[564];
	GArmoury* getNext;
	char padding2[580 - sizeof(padding1) - sizeof(getNext)];
	GArmyFlag* GArmyFlag;
	//DWORD GetNext = 564;// 0x234;
	//DWORD GetArmyFlag = 580;// 0x244;
	inline static void(__thiscall* Process)(DWORD* Armoury) = (void(__thiscall*)(DWORD * Armoury))(0x00817FD0);
	inline static GArmoury* (__thiscall* RecreateFlags)(void* Armoury) = (GArmoury * (__thiscall*)(void* Armoury))(0x00817EA0);
};

struct GCreature {
	char padding1[688];
	GCreaturePhysical* GCreaturePhysical;
	GCreatureMental* GCreatureMental;
	GCreatureEmotional* GCreatureEmotional;
	GAlignment* GAlignment;
	char padding2[700 - sizeof(GAlignment)];
	GPlayer* setPlayer;
	//DWORD GetCreaturePhysical = 688;// 0x2B0;
	//DWORD GetCreatureMental = 692;// 0x2B4;
	//DWORD GetCreatureEmotional = 696;// 0x2B8;
	//DWORD GetAlignment = 700;// 0x2BC;
	//DWORD UnkCreatureSet = 2548;// 0x9F4;
	//DWORD SetPlayer = 2592;// 0x0A20;
	//methods
	inline static DWORD(__thiscall* FinishActionUnsuccessfullyEx)(void* Creature, const char* Message, int, int) = (DWORD(__thiscall*)(void* Creature, const char* Message, int, int))(0x0045F4A0);
	inline static DWORD(__thiscall* ScriptPlayStaticAnimation)(void* Creature, int AnimInfo, float Duration) = (DWORD(__thiscall*)(void* Creature, int AnimInfo, float Duration))(0x004C0BD0);
	inline static DWORD(__thiscall* ScriptPlayIndividualAnimation)(void* Creature, int AnimInfo) = (DWORD(__thiscall*)(void* Creature, int AnimInfo))(0x004C0B20);
	inline static void(__thiscall* SetFizz)(void* Creature, float a3, float a4, bool Case) = (void(__thiscall*)(void* Creature, float a3, float a4, bool Case))(0x00455B90);
	inline static GMobileStatic* (__thiscall* GetToy)(void* Creature, int ToyID) = (GMobileStatic * (__thiscall*)(void* Creature, int ToyID))(0x00458810);
	inline static DWORD(__cdecl* SetCheatOverride)(void* Creature, float alignment, int size) = (DWORD(__cdecl*)(void* Creature, float alignment, int size))(0x00454810);
	inline static int(__thiscall* SetHeight)(int a1, float a2) = (int(__thiscall*)(int a1, float a2))(0x004577D0);
	inline static void(__thiscall* SetCurrentScriptTransitionalAttributeValue)(void* _Creature, int transitionType, float transitionAmount) = (void(__thiscall*)(void* _Creature, int transitionType, float transitionAmount))(0x00457B80);
	inline static int(__thiscall* SetPlayer)(void* _Creature, void* Player) = (int(__thiscall*)(void* _Creature, void* Player))(0x004597B0);
	inline static GCreature* (__cdecl* Create)(void* MapCoords, void* CreatureInfo, void* CreaturesPlayer, void* PlayersCreature) = (GCreature * (__cdecl*)(void* MapCoords, void* CreatureInfo, void* CreaturesPlayer, void* PlayersCreature))(0x00460A60);
	inline static void(__fastcall* ToBeDeleted)(void* Creature) = (void(__fastcall*)(void* Creature))(0x00459020);
	inline static void(__thiscall* SetScale)(void* Creature, float ScaleFactor) = (void(__thiscall*)(void* Creature, float ScaleFactor))(0x00455E00);
	inline static void(__thiscall* ForceActivityAndForceAction)(void* Creature, int a1, int a2, int a3, void* CreatureMental, int a5, int a6, int a7, int a8) = (void(__thiscall*)(void* Creature, int a1, int a2, int a3, void* CreatureMental, int a5, int a6, int a7, int a8))(0x00487E30);
	inline static int(__thiscall* StopWhatIAmDoing)(void* Creature, int a2, int a3) = (int(__thiscall*)(void* Creature, int a2, int a3))(0x0045E0D0);
	inline static int(__thiscall* CreaturePlan__Clear)(void* CreaturePlan) = (int(__thiscall*)(void* CreaturePlan))(0x004B9470);
};

struct GRand {
	inline static int(__cdecl* LocalRand)(int range) = (int(__cdecl*)(int range))(0x006129B0);
	inline static double(__cdecl* DebugGameRand)(float modulator, const char*, int seed) = (double(__cdecl*)(float modulator, const char*, int seed))(0x00612970);
};

struct GCreatureSubActionAgenda {
};

struct GCreaturePlan {
	char padding1[0x60];
	GCreatureSubActionAgenda GCreatureSubActionAgenda;

	inline static int(__thiscall* Clear)(void* GCreaturePlan) = (int(__thiscall*)(void* GCreaturePlan))(0x004B9470);
};


struct GCreatureDesires {
	BYTE gap0[240];
	DWORD dwordF0;
	BYTE gapF4[2316];
	DWORD dwordA00;
	DWORD dwordA04;
	DWORD dwordA08;
	BYTE gapA0C[232];
	DWORD dwordAF4;
	DWORD dwordAF8;
	DWORD dwordAFC;
	DWORD dwordB00;

	inline static GCreatureDesires* (__thiscall* SetToZero)(void*) = (GCreatureDesires * (__thiscall*)(void*))(0x0049D9E0);
};

struct GCreaturePhysical {
	char padding1[12];
	GLH3DCreature* GLH3DCreature;
	char padding2[76 - sizeof(padding1) - sizeof(GLH3DCreature)];
	GCreatureStats* GCreatureStats;
	//DWORD GetPhysicalStat = 76;// 0x4C;
	//DWORD GetCreature3D = 12;// 0x0C;
	//methods
	inline static int(__thiscall* SetSize)(void* GCreaturePhysical, float Size) = (int(__thiscall*)(void* GCreaturePhysical, float Size))(0x004B3450);
	inline static void(__thiscall* SetAge)(void* GCreaturePhysical, unsigned int Age) = (void(__thiscall*)(void* GCreaturePhysical, unsigned int Age))(0x004B3420);
	inline static int(__thiscall* SetHealth)(void* GCreaturePhysical, float Health) = (int(__thiscall*)(void* GCreaturePhysical, float Health))(0x004B34E0);
	inline static void(__thiscall* SetEnergy)(void* GCreaturePhysical, float Energy) = (void(__thiscall*)(void* GCreaturePhysical, float Energy))(0x004B3500);
	inline static void(__thiscall* SetFatness)(void* GCreaturePhysical, float Fatness) = (void(__thiscall*)(void* GCreaturePhysical, float Fatness))(0x004B34D0);
	inline static float(__thiscall* GetHealth)(void* GCreaturePhysical) = (float(__thiscall*)(void* GCreaturePhysical))(0x004B3380);
	inline static float(__thiscall* GetFatness)(void* GCreaturePhysical) = (float(__thiscall*)(void* GCreaturePhysical))(0x004B3370);
};

struct GCreatureStats {
	char padding1[104];
	float getFatness;
	char padding2[264 - sizeof(padding1) - sizeof(getFatness)];
	float getAge;
	float getMuscle;
	float unk1;
	float getEnergy;
	float getSize;
	char padding3[1648 - 280 - sizeof(getSize)];
	//DWORD GetFatness = 104;// 0x68;
	//DWORD GetAge = 264;// 0x108;
	//DWORD GetMuscle = 268;// 0x10C;
	//DWORD GetEnergy = 276;// 0x114;
	//DWORD GetSize = 280;// 0x118;
	//DWORD GetHealth = 1648;// 0x670;
};

struct GCreatureEmotional {
	char padding1[116];
	float getAnger;
	char padding2[148 - sizeof(padding1) - sizeof(getAnger)];
	float getFear;
	char padding3[180 - 148 - sizeof(getFear)];
	float getBoredom;
	//DWORD GetAnger = 116;// 0x74;
	//DWORD GetFear = 148;// 0x94;
	//DWORD GetBoredom = 180;// 0x0B4;
};

struct GLH3DCreature {
	char padding1[276];
	float getHairLength;
	char padding2[664 - sizeof(getHairLength) - sizeof(padding1)];
	//DWORD GetHairLenght = 664;// 0x298; //lea
	//DWORD GetHairLength = 276;// 0x114;
	//methods
	inline static int(__thiscall* EndAnyActions)(void* GLH3DCreature, int, int) = (int(__thiscall*)(void* GLH3DCreature, int, int))(0x00465390);
	inline static void(__thiscall* SetHairLength)(void* GLH3DCreature, float HairLength, bool Switch) = (void(__thiscall*)(void* GLH3DCreature, float HairLength, bool Switch))(0x00471B30);
	inline static GLHPoint* (__thiscall* GetLeftHand)(void* GLH3DCreature) = (GLHPoint * (__thiscall*)(void* GLH3DCreature))(0x00462920);
	inline static GLHPoint* (__thiscall* GetRightHand)(void* GLH3DCreature) = (GLHPoint * (__thiscall*)(void* GLH3DCreature))(0x004628D0);
	inline static GLHPoint* (__thiscall* GetBonePos)(void* GLH3DCreature, void* Limp) = (GLHPoint * (__thiscall*)(void* GLH3DCreature, void* Limp))(0x00464110);
	inline static float(__thiscall* GetHairLength)(void* GLH3DCreature) = (float(__thiscall*)(void* GLH3DCreature))(0x00471B10);
	inline static GLHPoint* (__thiscall* GetHeadPos)(void* GLH3DCreature) = (GLHPoint * (__thiscall*)(void* GLH3DCreature))(0x00464080);
};

struct GCreatureMental {
	char padding1[8];
	GCreatureDesires* GCreatureDesires;
	char padding2[2828 - sizeof(padding1) - sizeof(GCreatureDesires)];
	GCreaturePlan* GCreaturePlan;
	//DWORD GetCreatureDesire = 8;// 0x8;
	//DWORD GetCreatureBelief = 2828;// 0x0B0C;
	//DWORD GetCreaturePlan = 0x0B0C;
};

struct  GMobileStatic {
	char gap0[64];
	DWORD* pdword40;
	BYTE gap44[20];
	GObject3D* GObject3D;
};


struct GBW3dcore {
	char padding1[0x7CC];
	DWORD getDeviceDiag;
	//DWORD GetDeviceDiag = 0x7CC;
};

struct GMicroClimate {
	char padding1[148];
	GLHPoint* GLHPoint;
	char padding2[184 - sizeof(padding1) - sizeof(GLHPoint)];
	float setHeightOffGround;
	char padding3[216 - 184 - sizeof(setHeightOffGround)];
	float setDuration;
	float setLightningStrike;
	//DWORD GetLHPointPos = 148;// 0x94; //lea
	//DWORD SetHeightOffGround = 184;// 0x0B8;
	//DWORD SetDuration = 216;// 0x0D8;
	//DWORD SetLightningStrike = 220; //0x0DC;
	//methods
	inline static GMicroClimate* (__cdecl* Create)(void*, void*, int a3, float a4, int a5) = (GMicroClimate * (__cdecl*)(void*, void*, int a3, float a4, int a5))(0x007AC840);
	inline static void(__thiscall* SetRecommendedHeight)(void* GMicroClimate) = (void(__thiscall*)(void* GMicroClimate))(0x007AADF0);
	inline static void(__thiscall* SetPos)(void* GMicroClimate, void* LHPoint, bool Case) = (void(__thiscall*)(void* GMicroClimate, void* LHPoint, bool Case))(0x007AA010);
	inline static void(__thiscall* LightningStrike)(void* GMicroClimate, void*, float) = (void(__thiscall*)(void* GMicroClimate, void*, float))(0x007AC000);
	inline static float* (__thiscall* CloseDown)(void* GMicroClimate, float* Duration) = (float* (__thiscall*)(void* GMicroClimate, float* Duration))(0x007A8AC0);
	inline static int(__thiscall* ToBeDeleted)(void* GMicroClimate) = (int(__thiscall*)(void* GMicroClimate))(0x007A9EB0);
	inline static void(__thiscall* PlacePointAboveHere)(void* GMicroClimate, void* LHPoint) = (void(__thiscall*)(void* GMicroClimate, void* LHPoint))(0x007AA630);
	inline static int(__thiscall* SetNumberOfPoints)(void* GMicroClimate, int PointCount) = (int(__thiscall*)(void* GMicroClimate, int PointCount))(0x007A8BA0);
	inline static int(__thiscall* SetStorm)(void* GMicroClimate, float) = (int(__thiscall*)(void* GMicroClimate, float))(0x007A8E70);
	inline static GMicroClimate* (*CreateWithoutPos)() = (GMicroClimate * (*)())(0x007ABFA0);
	inline static int(__thiscall* SetOverCast)(void* GMicroClimate, float) = (int(__thiscall*)(void* GMicroClimate, float))(0x007A8DD0);
	inline static int(__thiscall* SetPrecipitation)(void* GMicroClimate, bool IsRain, bool IsSnow, float Probability) = (int(__thiscall*)(void* GMicroClimate, bool IsRain, bool IsSnow, float Probability))(0x007A9070);
	inline static int(__thiscall* SetRadiusY)(void* GMicroClimate, float) = (int(__thiscall*)(void* GMicroClimate, float))(0x007A8B60);
	inline static void(__thiscall* SetHeightOffGround)(void* GMicroClimate, void*) = (void(__thiscall*)(void* GMicroClimate, void*))(0x007AA110);
};

struct GGMenuSystem {
};

static GLandAlignment* gLandAlignment;
struct GLandAlignment {
	char padding1[0x0171AA70];
	float g_current_time;

	inline static void(__cdecl* UpdateTime)(float hour, float minute) = (void(__cdecl*)(float hour, float minute))(0x006E3CF0);
};

struct GVillagerInfo {
	char padding1[0x2C4];
	int getSex;
	inline static int(__cdecl* Find)(int TRIBE_TYPE, int SEX_TYPE) = (int(__cdecl*)(int TRIBE_TYPE, int SEX_TYPE))(0x0068B410);
};

struct GStateStack {
};

struct GStateDriven {
	char padding1[4];
	int getCurrentState;
	char padding2[56];
	GVillager* getGVillager;
	char padding3[20];
	GObject3D* getGObject3D;
	char padding4[1372];
	int isDead;
	char padding5[106];
	//DWORD GetCurrentStateId = 248;// 0x0F8;
	//DWORD IsInPlatoon = 1700;// 0x6A4;
	//DWORD GetSubState = 4;// 0x4;
	//DWORD IsDead = 1464;// 0x5B8;

	inline static int(__thiscall* SetMovementSystemToDefault)(void* Villager) = (int(__thiscall*)(void* Villager))(0x006838D0);
	inline static int(__thiscall* IsMovingForAnimation)(void* Villager) = (int(__thiscall*)(void* Villager))(0x006821F0);
	inline static int(__thiscall* SetTopStatePlus)(void* Villager, unsigned int a2, int a3, int a4) = (int(__thiscall*)(void* Villager, unsigned int a2, int a3, int a4))(0x006824E0);
	inline static int(__thiscall* SetMovementTarget)(void* Villager, void* MapCoords, int a1, int a2) = (int(__thiscall*)(void* Villager, void* MapCoords, int a1, int a2))(0x00682FA0);
	inline static int(__thiscall* SetLoadedAnim)(void* Villager) = (int(__thiscall*)(void* Villager))(0x00682930);
	inline static void(__thiscall* SetMovementSystem)(void* Villager, int Case) = (void(__thiscall*)(void* Villager, int Case))(0x00683610);
	inline static bool(__thiscall* IsReadyForNewAnimation)(void* Villager) = (bool(__thiscall*)(void* Villager))(0x00681BA0);
	inline static int(__thiscall* ProcessAnimOverride)(void* Villager) = (int(__thiscall*)(void* Villager))(0x00681E10);
	inline static GStateDriven* (__thiscall* SetAnimWithTransitionTime)(void* StateDriven, char* LHRefString, float a3, int a4) = (GStateDriven * (__thiscall*)(void* StateDriven, char* LHRefString, float a3, int a4))(0x00682F40);
	inline static void(__thiscall* StateDrivenMovementFighter__StopMovingWithoutResettingTarget)(void* _this) = (void(__thiscall*)(void* _this))(0x006D9B10);
	inline static int(__thiscall* StopMoving)(void* Villager) = (int(__thiscall*)(void* Villager))(0x00682180);
	inline static int(__thiscall* ToBeDeleted)(void* Villager) = (int(__thiscall*)(void* Villager))(0x00683570);
	inline static double(__thiscall* SetTopState)(void* Villager, int VILLAGER_SUBSTATE, int Case) = (double(__thiscall*)(void* Villager, int VILLAGER_SUBSTATE, int Case))(0x006824D0);
};

struct GSubState {
};


struct GVillager {
	char padding1[16];
	GMapCoords* getGMapCoords;
	char padding2[56 - sizeof(padding1) - sizeof(getGMapCoords)];
	GGameThingWithPos* getGGameThingWithPos;
	char padding3[64 - 56 - sizeof(getGGameThingWithPos)];
	GVillagerInfo* getGVillagerInfo;
	char padding4[136 - 64 - sizeof(getGVillagerInfo)];
	float getLife;
	char padding5[216 - 136 - sizeof(getLife)];
	bool isRecruiting;
	char padding6[248 - 216 - sizeof(isRecruiting)];
	GStateStack* getGStateStack;
	char padding7[256 - 248 - sizeof(getGStateStack)];
	GStateDriven* getGStateDriven;
	char padding8[708 - 256 - sizeof(getGStateDriven)];
	bool isFemale;
	char padding9[1464 - 708 - sizeof(isFemale)];
	bool isDead;
	char padding10[1524 - 1464 - sizeof(isDead)];
	bool isSkeleton;
	GVillager* getNext;
	int setSkeleton;
	char padding11[1540 - 1532 - sizeof(setSkeleton)];
	int getRightCarriedObject;
	char padding12[1556 - 1540 - sizeof(getRightCarriedObject)];
	int getLeftCarriedObject;
	char padding13[1574 - 1556 - sizeof(getLeftCarriedObject)];
	bool isPregnant;
	char padding14[1620 - 1574 - sizeof(isPregnant)];
	GTown* getGTown;
	char padding15[1700 - 1620 - sizeof(getGTown)];
	GPlatoon* getGPlatoon;

	//TEST
	char paddingFinal[100000];
	bool setUndead;

	//DWORD GetMapCoords = 16;// 0x10; //lea
	//DWORD GetGameThingWithPos = 56;// = 0x38;
	//DWORD GetSex = 64;// 0x40;
	//DWORD GetLife = 136;// 0x88;
	//DWORD IsRecruiting = 216;// 0x0D8;
	//DWORD GetStateStack = 248;// 0x0F8; //lea
	//DWORD GetStateDriven = 256;// 0x100;
	//DWORD IsFemale = 708;// 0x2C4;
	//DWORD IsDead = 1464;// 0x5B8;
	//DWORD IsSkeleton = 1524;// 0x5F4;
	//DWORD GetNextVillager = 1528;// 0x5F8;
	//DWORD SetSkeleton = 1532;// 0x5FC;
	//DWORD GetRightCarriedObject = 1540;// 0x604;
	//DWORD GetLetfCarriedObject = 1556;// 0x614;
	//DWORD IsPregnant = 1574;// 0x626;
	//DWORD GetVillagerStateStack = 1580;// 0x62C;
	//DWORD GetTown = 1620;// 0x654;
	//DWORD GetPlatoon = 1700;// 0x6A4;
	//methods

	inline static int(__thiscall* DecideWhatToDo)(void* Villager) = (int(__thiscall*)(void* Villager))(0x006B5670);
	inline static int(__thiscall* SetArmyUnitType)(void* Villager, int PLATOON_INFO) = (int(__thiscall*)(void* Villager, int PLATOON_INFO))(0X0068CC90);
	inline static void(__thiscall* SetSecondCarriedObject)(void* Villager, int CARRIED_OBJECT_INFO_ENUM, bool ShouldNotChange) = (void(__thiscall*)(void* Villager, int CARRIED_OBJECT_INFO_ENUM, bool ShouldNotChange))(0x0068C2E0);
	inline static void(__thiscall* SetCarriedObject)(void* Villager, int CARRIED_OBJECT_INFO_ENUM, bool ShouldNotChange) = (void(__thiscall*)(void* Villager, int CARRIED_OBJECT_INFO_ENUM, bool ShouldNotChange))(0x00690A10);
	inline static int* (__thiscall* GetCompositeMesh)(void* Villager, void** LHRefStringData) = (int* (__thiscall*)(void* Villager, void** LHRefStringData))(0x00690440);
	inline static GVillager* (__thiscall* SetSkeleton)(void* Villager, bool IsSkeleton) = (GVillager * (__thiscall*)(void* Villager, bool IsSkeleton))(0x006943C0);
	inline static int(__thiscall* GetPlatoonInfo)(void* Villager) = (int(__thiscall*)(void* Villager))(0x00690790);
	inline static int(__thiscall* ChangeAttachCarriedObject)(void* Villager, DWORD a2, DWORD a3) = (int(__thiscall*)(void* Villager, DWORD a2, DWORD a3))(0x00690A10);
	inline static void* (__thiscall* GetDetailMesh)(void* Villager, void* LHRefString) = (void* (__thiscall*)(void* Villager, void* LHRefString))(0x006950E0);
	inline static char* (__thiscall* GetMesh)(void* Villager, void* LHRefString) = (char* (__thiscall*)(void* Villager, void* LHRefString))(0x006950C0);
	inline static DWORD(__thiscall* GetInfo)(void* Villager) = (DWORD(__thiscall*)(void* Villager))(0x0068E180);
	inline static int(__thiscall* SetFormationPointData)(void* Villager, int PointData) = (int(__thiscall*)(void* Villager, int PointData))(0x0068DF60);
	inline static int(__thiscall* ProcessState)(void* Villager) = (int(__thiscall*)(void* Villager))(0x00694990);
	inline static signed int(__thiscall* ChildDecideWhatToDo)(void* Villager) = (signed int(__thiscall*)(void* Villager))(0x006B4020);
	inline static int(__thiscall* DecideHowToSleep)(void* Villager) = (int(__thiscall*)(void* Villager))(0x006B2680);
	inline static GVillager* (__thiscall* ResolveLoad)(void* Villager) = (GVillager * (__thiscall*)(void* Villager))(0x00694280);
	inline static void(__thiscall* VillagerDead)(void* Villager, int DeathReason, void* GPlayer, int a4, int a5, int IsAlive) = (void(__thiscall*)(void* Villager, int DeathReason, void* GPlayer, int a4, int a5, int IsAlive))(0x00690AF0);
	inline static GPlayer* (__thiscall* GetPlayer)(void* Villager) = (GPlayer * (__thiscall*)(void* Villager))(0x0068F5A0);
	inline static int(__thiscall* ToBeDeleted)(void* Villager) = (int(__thiscall*)(void* Villager))(0x00692220);
	inline static int(__thiscall* SetToZero)(void* Villager) = (int(__thiscall*)(void* Villager))(0x00691E50);
	inline static int(__thiscall* SetDead)(void* Villager) = (int(__thiscall*)(void* Villager))(0x0068C8E0);
	inline static void(__thiscall* DeadAnimation)(void* Villager) = (void(__thiscall*)(void* Villager))(0x00676CB0);
	inline static void(__thiscall* DyingAnimation)(void* Villager) = (void(__thiscall*)(void* Villager))(0x00676C30);
	inline static bool(__thiscall* CallVirtualFunctionsForCreation)(void* NewVillager, void* Villager) = (bool(__thiscall*)(void* NewVillager, void* Villager))(0x0068B540);
	inline static GVillager* (__thiscall* Villager)(void* Villager, void* MapCoords, int VILLAGER_INFO, unsigned int AGE, int IsSkeleton) = (GVillager * (__thiscall*)(void* Villager, void* MapCoords, int VILLAGER_INFO, unsigned int AGE, int IsSkeleton))(0x00694080);
	inline static GVillager* (__cdecl* Create)(void* MapCoords, int VILLAGER_INFO, unsigned int AGE, int isSkeleton) = (GVillager * (__cdecl*)(void* MapCoords, int VILLAGER_INFO, unsigned int AGE, int isSkeleton))(0x00694220);
	inline static GPlatoon* (__fastcall* RemoveFromMyPlatoon)(void* Villager) = (GPlatoon * (__fastcall*)(void* Villager))(0x0068F7A0);
	inline static bool(__thiscall* AddToPlatoon)(void* Villager, void* Platoon) = (bool(__thiscall*)(void* Villager, void* Platoon))(0x0068F6C0);
	inline static void(__thiscall* SetAnimOverride)(void* Villager, char* LHRefString) = (void(__thiscall*)(void* Villager, char* LHRefString))(0x008059A0);
	inline static char(__thiscall* ResetStateStack)(void* Villager, int Switch) = (char(__thiscall*)(void* Villager, int Switch))(0x0068E700);
	inline static bool(__thiscall* IsAvailableForTraining)(void* Villager, int a2, int a3) = (bool(__thiscall*)(void* Villager, int a2, int a3))(0x0068EE10);
	inline static bool(__thiscall* IsAvailableForGame)(void* Villager) = (bool(__thiscall*)(void* Villager))(0x0068E1E0);
	inline static bool(__thiscall* IsDrowning)(void* Villager) = (bool(__thiscall*)(void* Villager))(0x0068C710);
};

struct GScript {

	char padding1[0x8C];
	GTown* getTown;

	inline static int(__cdecl* GetSubType)(void*) = (int(__cdecl*)(void*))(0x00737070);
	inline static int(__cdecl* AttachToTown)(void* GScript, int, void* GTown) = (int(__cdecl*)(void* GScript, int, void* GTown))(0x0072C5D0);
	inline static int(__cdecl* AttachToTownLoopFunction)(void*) = (int(__cdecl*)(void*))(0x0072C4F0);
	inline static int(__cdecl* PlaySoundEffect)(const char* Name, float Volume, float Pitch, float* LHPoint) = (int(__cdecl*)(const char* Name, float Volume, float Pitch, float* LHPoint))(0x00752FC0);
	inline static DWORD_PTR(__cdecl* CreateScriptThing)(void* GLHPoint, int SCRIPT_OBJECT_TYPE, int INFO, float angle, int scale) = (DWORD_PTR(__cdecl*)(void* GLHPoint, int SCRIPT_OBJECT_TYPE, int INFO, float angle, int scale))(0x0072E7D0);
};

struct GAbode {
	char padding1[8];
	GAbode* getNext;
	char padding2[16 - sizeof(getNext) - sizeof(padding1)];
	GMapCoords* getGMapCoords;
	char paddin3[60 - 16 - sizeof(getGMapCoords)];
	//int getInteractionType;
	GAbodeInfo* getGAbodeInfo;
	char padding4[448 /*- 64*/ - sizeof(getGAbodeInfo)];
	GTown* getGTown;
	GVillager* getGVillager;
	GTownJobManager* getGTownJobManager;
	char padding5[540 - 456 - sizeof(getGVillager)];
	int getTribeType;
	//DWORD GetNextAbode = 8;// 0x8;
	//DWORD GetMapCoords = 16;// 0x10;
	//DWORD GetGetInteractionType = 60;// 0x3C;
	//DWORD GetAbodeInfo = 64;// 0x40;
	//DWORD GetTown = 448;// 0x1C0;
	//DWORD GetTownJobManager = 452;// 0x1C4;
	//DWORD GetVillager = 456;// 0x1C8;
	//DWORD GetStateDrivenFlock = 484;// 0x1E4;
	//DWORD GetTribeType = 540;// 0x21C;
	//DWORD GetConstantAnimation = 2608;// 0x0A30;
	//methods
	inline static int(__thiscall* MarkForUnbuild)(void*, bool, bool shouldPlayDemolishSound) = (int(__thiscall*)(void*, bool, bool shouldPlayDemolishSound))(0x008133B0);
	inline static bool(__thiscall* DestroyedByEffect)(void* GAbode) = (bool(__thiscall*)(void* GAbode))(0x0080DF90);
	inline static GAbode* (__thiscall* GetPlayer)(void* GAbode) = (GAbode * (__thiscall*)(void* GAbode))(0x0080ED70);
	inline static int(__thiscall* GetTribeType)(void* GAbode) = (int(__thiscall*)(void* GAbode))(0x00811350);
	inline static int(__thiscall* MakeFunctional)(void* GAbode) = (int(__thiscall*)(void* GAbode))(0x008160B0);
	inline static int(__thiscall* GetAbodeType)(void* GAbode) = (int(__thiscall*)(void* GAbode))(0x00811480);
	inline static GAbode* (__thiscall* ResolveLoad)(void* GAbode) = (GAbode * (__thiscall*)(void* GAbode))(0x00815FE0);
	inline static GAbode* (__thiscall* CreateAttachedWildlife)(void* GAbode) = (GAbode * (__thiscall*)(void* GAbode))(0x00810450);
	inline static GAbode* (__thiscall* InterfaceSetInMagicHand)(void* abode, void* ifaceStatus) = (GAbode * (__thiscall*)(void* abode, void* ifaceStatus))(0x0080EEF0);
};

struct GAbodeInfo {
	char padding1[20];
	GAbode* getGAbode;
	char padding2[484 - 20 - sizeof(padding1)];
	int getAbodeType;
	int getAbodeNumber;
	//DWORD GetAbode = 20; //0x14;
	//DWORD GetAbodeType = 484; //0x1E4;
	//DWORD GetAbodeNumber = 488;// 0x1E8;
	//methods
	inline static GAbodeInfo* (__cdecl* Find)(int TRIBE_TYPE, int ABODE_NUMBER) = (GAbodeInfo * (__cdecl*)(int TRIBE_TYPE, int ABODE_NUMBER))(0x0080E740);
	inline static int(__thiscall* GetAbodeNumber)(void* GAbodeInfo) = (int(__thiscall*)(void* GAbodeInfo))(0x006A3F30);
};

struct GHandMachine {
	char padding0[0x10];
	GInterfaceCollisionData* getGInterfaceCollisionData;
	char padding1[40 - 0x10 - sizeof(getGInterfaceCollisionData)];
	GMorphable* GMorphable;
	GLHPoint getGLHPoint;
	char padding2[620 - 44 - sizeof(getGLHPoint)];
	GObject* GObject;
	//DWORD getGInterfaceCollusionData = 0x10;
	//DWORD Position = 44;// 0x2C; //lea
	//DWORD ObjectHeld = 620;// 0x26C;
	//DWORD GetMorphable = 40;// 0x28;
	//methods
	inline static GHandMachine* (__thiscall* GetWristPosition)(void* GHandMachine, void* LHPoint) = (GHandMachine * (__thiscall*)(void* HandMachine, void* LHPoint))(0x00666A30);
	inline static float(__thiscall* GetCurrentScale)(void* GHandMachine) = (float(__thiscall*)(void* HandMachine))(0x00665ED0);
	inline static DWORD_PTR(__thiscall* GetHeldObject)(void* GHandMachine) = (DWORD_PTR(__thiscall*)(void* _this))(0x00665C50);
	inline static GLHPoint* (__thiscall* GetPosition)(void* GHandMachine) = (GLHPoint * (__thiscall*)(void* HandMachine))(0x00665C20);
};

struct GLHScreen {
	char padding1[0x64];
	int windowedMode;
	char padding2[0x01D73160 - sizeof(windowedMode) - sizeof(padding1)];
	GLHScreen* lhScreen;

	inline static DWORD RunInMSWindow_int__currently_changing_mode = 0x01D7A220;
	//methods
	inline static int(__cdecl* FullScreenAssertFunction)() = (int(__cdecl*)())(0x00610F70);
	inline static int(__thiscall* RunInMSWindow)(void* LHScreen, bool IsFullScreen) = (int(__thiscall*)(void* LHScreen, bool IsFullScreen))(0x009A9C30);
	inline static BOOL(__thiscall* SetFullscreenMode)(void* LHScreen, bool IsFullScreen) = (BOOL(__thiscall*)(void* LHScreen, bool IsFullScreen))(0x009A9760);
};

struct GObject {
	char padding1[64];
	DWORD getInfo;
	char padding2[132 - 64 - sizeof(getInfo)];
	GLHRefString* getLHRefstring;
	char padding3[332 - 132 - sizeof(getLHRefstring)];
	float getFixedBuildPercentage;
	//DWORD GetInfo = 64;// 0x40;
	//DWORD GetLHRefString = 132;// 0x84; //lea
	//DWORD GetFixedBuildPercentage = 332;// 0x14C;
	struct GInfo {
		DWORD GetType = 16;// 0x10;
	};

	inline static int(__thiscall* GetType)(void*) = (int(__thiscall*)(void*))(0x004FEB80);
	inline static void(__thiscall* SetXYZAngles)(void*, void*) = (void(__thiscall*)(void*, void*))(0x005AED20);
	inline static GObject* (__thiscall* CopyPosToOldPos)(void*) = (GObject * (__thiscall*)(void*))(0x004FD070);
	inline static int* (__thiscall* CreateSmokyStuff)(void** Object, int a2, float a3, int a4) = (int* (__thiscall*)(void** Object, int a2, float a3, int a4))(0x004FC860);
	inline static GObject* (__thiscall* GetDetailMesh)(void* Object, void* LHRefString) = (GObject * (__thiscall*)(void* Object, void* LHRefString))(0x004FCF80);
	inline static char* (__thiscall* GetMesh)(void* Object) = (char* (__thiscall*)(void* Object))(0x004FCF80);
	inline static int(__thiscall* SetPosSafe)(void* Object, void* MapCoords) = (int(__thiscall*)(void* Object, void* MapCoords))(0x004FA510);
	inline static int(__thiscall* DeleteEffects)(void* Object) = (int(__thiscall*)(void* Object))(0x004FB2D0);
	inline static GObject* (__thiscall* SetAnimation)(void* Object, void* LHRefString) = (GObject * (__thiscall*)(void* Object, void* LHRefString))(0x004FBCD0);
	inline static int(__thiscall* ToBeDeleted)(void* Object) = (int(__thiscall*)(void* Object))(0x004FFB00);
	inline static GObject3D* (__thiscall* GetObject3D)(void* Object) = (GObject3D * (__thiscall*)(void* Object))(0x004FB0C0);
	inline static void(__thiscall* AddVisual)(void* Object, void* VisualEffect) = (void(__thiscall*)(void* Object, void* VisualEffect))(0x00500B80);
	inline static int(__thiscall* InterfaceSetInMagicHand)(void* Object, void* GInterfaceStatus) = (int(__thiscall*)(void* Object, void* GInterfaceStatus))(0x004FAF20);
	inline static char(__thiscall* GetExtraPosIndexFromName)(void* Object, void* a2, char* LHRefString) = (char(__thiscall*)(void* Object, void* a2, char* LHRefString))(0x004FC300);
};

struct GObject3D {
	char padding1[24];
	GLH3DSceneObject* getLH3DSceneObject;
	char padding2[32 - 24 - sizeof(getLH3DSceneObject)];
	GLH3DAnimPlayer* getLH3DAnimPlayer;
	GLHRefString* getLHRefString;
	char padding3[88 - 36 - sizeof(getLHRefString)];
	GObject* getObject;
	char padding4[124 - 88 - sizeof(getObject)];
	GLHPoint getLHPoint;
	//DWORD GetLH3DSceneObject = 24;// 0x18;
	//DWORD GetLH3DAnimPlayer = 32;// 0x20;
	//DWORD GetLHRefString = 36;// 0x24;
	//DWORD getObj = 88;// 0x58;
	//DWORD GetPos = 124;// 0x7C; //lea

	inline static void(__thiscall* UpdateGraphics)(void* Object3D) = (void(__thiscall*)(void* Object3D))(0x00838A30);
	inline static void* (__thiscall* GetPositionMatrix)(void* Object3D) = (void* (__thiscall*)(void* Object3D))(0x008385D0);
	inline static bool(__thiscall* IsCurrentAnim)(void* Object3D, void* LHRefString) = (bool(__thiscall*)(void* Object3D, void* LHRefString))(0x00838760);
	inline static void(__thiscall* SetPosYScale)(void* Object3D, void* LHPoint, float, float) = (void(__thiscall*)(void* Object3D, void* LHPoint, float, float))(0x00839D90);
	inline static void(__thiscall* SetPosition__MapCoords)(void* Object3D, void* MapCoords) = (void(__thiscall*)(void* Object3D, void* MapCoords))(0x00839F30);
	inline static void(__thiscall* SetColourF)(void* Object3D, float R, float G, float B, float Alpha, float Duration) = (void(__thiscall*)(void* Object3D, float R, float G, float B, float Alpha, float Duration))(0x008381D0);
	inline static void(__thiscall* SetPosition)(void* Object3D, void* LHPoint) = (void(__thiscall*)(void* Object3D, void* LHPoint))(0x00839D00);
	inline static void(__thiscall* SetAnim)(void* Object3D, char* LHRefString, float a3) = (void(__thiscall*)(void* Object3D, char* LHRefString, float a3))(0x00839960);
	inline static void(__thiscall* SetMesh)(void* Object3D, void* LHRefString, bool Case) = (void(__thiscall*)(void* Object3D, void* LHRefString, bool Case))(0x00839610);
	inline static int(__thiscall* Show)(void* Object3D, bool Case) = (int(__thiscall*)(void* Object3D, bool Case))(0x00838630);
	inline static GLHPoint* (__thiscall* GetPosition)(void* ThisObject) = (GLHPoint * (__thiscall*)(void* ThisObject))(0x008385F0);
	inline static void(__cdecl* Create)(int a1, ...) = (void(__cdecl*)(int a1, ...))(0x0083AB00);
	inline static void(__thiscall* GetExtraPosIndexFromName)(void* Object3D, void* EngineModel, char* LHRefString) = (void(__thiscall*)(void* Object3D, void* EngineModel, char* LHRefString))(0x008388C0);
	inline static void(__thiscall* SetMeshEngineBase)(void* Object3D, void* LHRefString, int zero) = (void(__thiscall*)(void* Object3D, void* LHRefString, int zero))(0x008397E0);
	inline static DWORD(__thiscall* GetMeshName)(void* Object3D, void* LHRefString) = (DWORD(__thiscall*)(void* Object3D, void* LHRefString))(0x00838660);
	inline static void(__thiscall* SetAlpha)(void* Object3D, float Amount) = (void(__thiscall*)(void* Object3D, float Amount))(0x00838DE0);

};

struct GAmbientAnimal {
	inline static GAmbientAnimal* (__cdecl* CreateFlock)(int amount, bool, GMapCoords*, int GAmbientAnimalInfo, GTown*, bool isRandPos, float scale, int) = (GAmbientAnimal * (__cdecl*)(int amount, bool, GMapCoords*, int GAmbientAnimalInfo, GTown*, bool isRandPos, float scale, int))(0x00806F50);
};

struct GLH3DAnimPlayer {

	DWORD GetLHRefString = 0x0CC; //lea
	DWORD IsImmediate = 0x0D0;
	DWORD GetAnimationSystem = 0x8;	 //lea

	struct GAnimationSystem {

		DWORD SpecArr = 0x8;
		DWORD SetDuration = 0x44;

	};

};

struct GArmyFlag {

	char padding1[64];
	int armyFlagInfo;
	char padding2[88 - 64 - sizeof(armyFlagInfo)];
	GObject3D* object3D;
	char padding3[252 - 88 - sizeof(object3D)];
	GTown* town;
	char pading4[600 - 252 - sizeof(town)];
	DWORD recruitmentTent;
	char padding5[620 - 600 - sizeof(recruitmentTent)];
	DWORD getState;
	char padding6[648 - 620 - sizeof(getState)];
	GPlatoon* getGPlatoon;
	DWORD isDoingPlayerSelection;
	char padding7[664 - 652 - sizeof(isDoingPlayerSelection)];
	GVisualEffect* getVisualEffect;
	char padding8[676 - 664 - sizeof(getVisualEffect)];
	DWORD platoonRecruitmentInterface;
	GGameThingWithPos* getGameThing;
	DWORD GetPlatoonActionData;

	//DWORD GetArmyFlagInfo = 64;// 0x40;
	//DWORD GetObject3D = 88;// 0x58;
	//DWORD GetTown = 252;// 0x0FC;
	//DWORD GetRecruitmentTentMesh = 600;// 0x258; //lea
	//DWORD GetState = 620;// 0x26C; //set pluckable
	//DWORD GetPlatoon = 648;// 0x288;
	//DWORD IsDoingPlayerSelection = 652;// 0x28C;
	//DWORD GetVisualEffect = 664;// 0x298;
	//DWORD GetPlatoonRecruitmentInterface = 676;// 0x2A4;
	//DWORD GetGameThing = 680;// 0x2A8;
	//DWORD GetPlatoonActionData = 684;// 0x2AC;
	//DWORD GetGameThing				= 0x290;

	inline static void(__thiscall* PlayFlagPickupSpeech)(void* ArmyFlag) = (void(__thiscall*)(void* ArmyFlag))(0x00405070);
	inline static void(__thiscall* PlayActionAcknowledgeSpeech)(void* ArmyFlag, int Case, int IsItAttackSpeech) = (void(__thiscall*)(void* ArmyFlag, int Case, int IsItAttackSpeech))(0x00405100);
	inline static int(__thiscall* ToBeDeleted)(void* ArmyFlag) = (int(__thiscall*)(void* ArmyFlag))(0x004057B0);
	inline static DWORD(__thiscall* GetPlayer)(void* ArmyFlag) = (DWORD(__thiscall*)(void* ArmyFlag))(0x00403720);
	inline static int(__thiscall* GatherTroops)(void* ArmyFlag) = (int(__thiscall*)(void* ArmyFlag))(0x00408C30);
	inline static int(__thiscall* GetTribeType)(void* ArmyFlag) = (int(__thiscall*)(void* ArmyFlag))(0x00405000);
	inline static int(__thiscall* GetPlatoonInfoEnum)(void* ArmyFlag) = (int(__thiscall*)(void* ArmyFlag))(0x00405330);
	inline static void(__thiscall* EnterGatherTroops)(void* ArmyFlag, int PLATOON_INFO_ENUM) = (void(__thiscall*)(void* ArmyFlag, int PLATOON_INFO_ENUM))(0x00405FD0);
	inline static int(__thiscall* PlatoonCreateExecute)(void* ArmyFlag, void* GInterface, int TRIBE_TYPE, int ARMY_UNIT_TYPE, void* MapCoords, int Case) = (int(__thiscall*)(void* ArmyFlag, void* GInterface, int TRIBE_TYPE, int ARMY_UNIT_TYPE, void* MapCoords, int Case))(0x00406410);
	inline static int(__thiscall* GetPlatoonInfo)(void* ArmyFlag) = (int(__thiscall*)(void* ArmyFlag))(0x00405360);
	inline static signed int(__thiscall* ProcessInHand)(void* ArmyFlag) = (signed int(__thiscall*)(void* ArmyFlag))(0x00406DF0);
	inline static bool(__thiscall* ValidForPlaceInHand)(void* ArmyFlag, void* GInterfaceStatus) = (bool(__thiscall*)(void* ArmyFlag, void* GInterfaceStatus))(0x00405880);
	inline static signed int(__thiscall* Process)(void* ArmyFlag) = (int(__thiscall*)(void* ArmyFlag))(0x004092F0);
	inline static const char* (__thiscall* GetFlagPickupSpeech)(void* ArmyFlag) = (const char* (__thiscall*)(void* ArmyFlag))(0x00403C50);
	inline static const char* (__thiscall* GetMoveAcknowledgeSpeech)(void* ArmyFlag, char* edi) = (const char* (__thiscall*)(void* ArmyFlag, char* edi))(0x00403D20);
	inline static const char* (__thiscall* GetWallAcknowledgeSpeech)(void* ArmyFlag, char* edi) = (const char* (__thiscall*)(void* ArmyFlag, char* edi))(0x004041F0);
	inline static const char* (__thiscall* GetMergeAcknowledgeSpeech)(void* ArmyFlag, char* edi) = (const char* (__thiscall*)(void* ArmyFlag, char* edi))(0x00404190);
	inline static const char* (__thiscall* GetDisbandAcknowledgeSpeech)(void* ArmyFlag, char* edi) = (const char* (__thiscall*)(void* ArmyFlag, char* edi))(0x004041D0);
	inline static const char* (__thiscall* GetLinkAcknowledgeSpeech)(void* ArmyFlag, char* edi) = (const char* (__thiscall*)(void* ArmyFlag, char* edi))(0x004040D0);
	inline static const char* (__thiscall* GetAttackAcknowledgeSpeech)(void* ArmyFlag, char* edi) = (const char* (__thiscall*)(void* ArmyFlag, char* edi))(0x00403EF0);
	inline static const char* (__thiscall* GetCaptureAcknowledgeSpeech)(void* ArmyFlag, char* edi) = (const char* (__thiscall*)(void* ArmyFlag, char* edi))(0x00403FD0);


	struct GArmyFlagInfo {

		DWORD FlagType = 0x254; //Melee or Range
		DWORD GetTribeType = 0x28C;

	};

};

struct GSiegeWeaponFlag {

	char padding1[64];
	DWORD getInfo;
	char padding2[88 - 64 - sizeof(getInfo)];
	GObject3D* getGObject3D;
	char padding3[252 - 88 - sizeof(getGObject3D)];
	GTown* getTown;
	char padding4[592 - 252 - sizeof(getTown)];
	int isInMagicHand;
	GWorkShop* getWorkShop;
	GSiegeWeaponFlag* getSiegeWeaponFlag;
	GLHRefString* getLhRefString;
	DWORD siegeWeaponActionData;

	//DWORD GetInfo = 64;// 0x40;
	//DWORD GetObject3D = 88;// 0x58;
	//DWORD GetTown = 252;// 0x0FC;
	//DWORD IsInMagicHand = 592;// 0x250;
	//DWORD GetWorkShop = 596;// 0x254;
	//DWORD GetSiegeWeapon = 600;// 0x258;

	//DWORD GetLHRefString = 604;// 0x25C;
	//DWORD GetSiegeWeaponActionData = 608;// 0x260;

	inline static int(__thiscall* ProcessInHand)(void* siegeWeaponFlag) = (int(__thiscall*)(void* siegeWeaponFlag))(0x0044E580);
	inline static int(__thiscall* Process)(void* siegeWeaponFlag) = (int(__thiscall*)(void* siegeWeaponFlag))(0x0044F4C0);
	inline static void(__thiscall* PlayFlagPickupSpeech)(void* siegeWeaponFlag) = (void(__thiscall*)(void* siegeWeaponFlag))(0x0044F8F0);
	inline static char(__thiscall* GrabResourcesFromTown)(void* siegeWeaponFlag) = (char(__thiscall*)(void* siegeWeaponFlag))(0x0044EC30);
	inline static DWORD(__cdecl* Create)(void* siegeWeaponFlag) = (DWORD(__cdecl*)(void* siegeWeaponFlag))(0x0044FBA0);
	inline static char* (__thiscall* GetMesh)(void* siegeWeaponFlag, void* LHRefString) = (char* (__thiscall*)(void* siegeWeaponFlag, void* LHRefString))(0x0044E540);
	inline static int(__thiscall* GetDetailMesh)(void* siegeWeaponFlag, void*) = (int(__thiscall*)(void* siegeWeaponFlag, void*))(0x0044E560);
	inline static DWORD(__thiscall* SetMeshForTribe)(void* siegeWeaponFlag, int TribeType) = (DWORD(__thiscall*)(void* siegeWeaponFlag, int TribeType))(0x0044E810);
	inline static DWORD(__thiscall* SetMesh)(void* siegeWeaponFlag, void* LHRefString) = (DWORD(__thiscall*)(void* siegeWeaponFlag, void* LHRefString))(0x0044E4F0);
	inline static const char* (__thiscall* GetFlagPickupSpeech)(void* siegeWeaponFlag, char* edi) = (const char* (__thiscall*)(void* siegeWeaponFlag, char* edi))(0x0044EE50);
	inline static const char* (__thiscall* GetMoveAcknowledgeSpeech)(void* siegeWeaponFlag, char* SetPosition) = (const char* (__thiscall*)(void* siegeWeaponFlag, char* edi))(0x0044EF20);
	inline static const char* (__thiscall* GetLinkAcknowledgeSpeech)(void* siegeWeaponFlag, char* edi) = (const char* (__thiscall*)(void* siegeWeaponFlag, char* edi))(0x0044F200);
	inline static const char* (__thiscall* GetAttackAcknowledgeSpeech)(void* siegeWeaponFlag, char* edi) = (const char* (__thiscall*)(void* siegeWeaponFlag, char* edi))(0x0044F0F0);
	inline static void(__thiscall* SetTown)(void* siegeWeaponFlag, void* Town) = (void(__thiscall*)(void* siegeWeaponFlag, void* Town))(0x0044F5A0);
	inline static DWORD(__thiscall* SiegeWeaponFlag)(void* siegeWeaponFlag, void* MapCoords, int* GsiegeWeaponFlagInfo) = (DWORD(__thiscall*)(void* siegeWeaponFlag, void* MapCoords, int* GsiegeWeaponFlagInfo))(0x0044FB30);
	inline static DWORD(__thiscall* SiegeWeaponActionData__SiegeWeaponActionData)(void* siegeWeaponFlag) = (DWORD(__thiscall*)(void* siegeWeaponFlag))(0x0044B190);
	inline static DWORD(__thiscall* InterfaceSetInMagicHand)(void* siegeWeaponFlag, void* GInterfaceStatus) = (DWORD(__thiscall*)(void* siegeWeaponFlag, void* GInterfaceStatus))(0x0044FCB0);
};

struct GSiegeWeapon {
	inline static DWORD(__cdecl* Create)(void*, DWORD* MapCoords, int LEVEL) = (DWORD(__cdecl*)(void*, DWORD * MapCoords, int LEVEL))(0x004480F0);
	inline static double(__thiscall* rocessRecruitment)(void*) = (double(__thiscall*)(void*))(0x00446DF0);
};

struct GVillagerInteractionManager {
	inline static bool(__thiscall* CanVillagerBeAddedToInteraction)(void*, void* villager, int Case) = (bool(__thiscall*)(void*, void* villager, int Case))(0x006A16D0);
	inline static void(__thiscall* AddVillagerToInteraction)(void*, void* villager, int Case, int a1) = (void(__thiscall*)(void*, void* villager, int Case, int a1))(0x006A2E50);
};

struct GArmyFlagBase {

	char padding1[300];
	GVisualEffect* getVisualEffect;
	float visualEffectDuration;

	//DWORD GetVisualEffectDuration = 304;// 0x130;
	//DWORD SetVisualEffect = 300;// 0x12C;

	inline static int(__thiscall* GetCorrectAppliedType)(void*) = (int(__thiscall*)(void*))(0x0040A1B0);
	inline static int(__thiscall* CreateAppliedPositionVisual)(void*) = (int(__thiscall*)(void*))(0x0040AEB0);
	inline static int(__thiscall* CallVirtualFunctionsForCreation)(void*, void* object) = (int(__thiscall*)(void*, void* object))(0x0040A440);
};

struct GFixed {

	DWORD GetVillagerInteractionManager = 0x1B8;

};

struct GSettings {

	DWORD SetQuestDirectory = 0x8;   //lea
	DWORD SetMapFile = 0x210; //lea
	DWORD GetEnums = 0x10C; //lea

};

struct GTownCentreStatue {
	char padding1[88];
	GObject3D* getObject3D;
	char padding2[224 - 88 - sizeof(getObject3D)];
	GTown* getTown;
	GAlignment* getAlignment;
	char padding3[280 - 228 - sizeof(getAlignment)];
	GObject3D* getPlinthObject;
	GObject* getEngineModel;
	char padding4[292 - 284 - sizeof(getEngineModel)];
	GObject3D* getDishObject;
	GObject* getObjectModel;
	char padding7[316 - 296 - sizeof(getObjectModel)];
	DWORD getStatueState;
	char padding5[680 - 316 - sizeof(getStatueState)];
	GMicroClimate* getMicroClimate;


	//DWORD GetObject3D = 88;// 0x58;
	//DWORD GetTown = 224;// 0x0E0;
	//DWORD GetGAlignment = 228;// 0x0E4;
	//DWORD SetPlinthObject = 280;// 0x118;
	//DWORD GetEngineModel = 284;// 0x11C;

	//DWORD SetDishObject = 292;// 0x124;
	//DWORD GetObjectModel = 296;// 0x128;
	//DWORD GetStatueState = 316;// 0x13C;
	//DWORD GetMicroClimate = 680;// 0x2A8;

	inline static GPlayer* (__thiscall* GetPlayer)(void*) = (GPlayer * (__thiscall*)(void*))(0x0078D050);
	inline static double(__fastcall* Draw)(void*) = (double(__fastcall*)(void*))(0x0078D420);
	inline static double(__fastcall* CreatePlinthIfNecessary)(void*) = (double(__fastcall*)(void*))(0x0078D160);
	inline static DWORD* (__fastcall* UpdatePlinth)(void*) = (DWORD * (__fastcall*)(void*))(0x0078CB90);
	inline static DWORD* (__thiscall* UpdateBowlFire)(void*) = (DWORD * (__thiscall*)(void*))(0x0078CDE0);
	inline static int(__thiscall* Process)(void*) = (int(__thiscall*)(void*))(0x0078DA60);
	inline static int(__thiscall* ToBeDeleted)(void*) = (int(__thiscall*)(void*))(0x0078DD10);
	inline static DWORD(__thiscall* GetTCStatueMesh)(void*, DWORD* a2) = (DWORD(__thiscall*)(void*, DWORD * a2))(0x0078CEC0);
	inline static char(__thiscall* GetMesh)(void*, DWORD* Town) = (char(__thiscall*)(void*, DWORD * Town))(0x0078D240);
	inline static double(__thiscall* CallVirtualFunctionsForCreation)(void*, DWORD* MapCoords) = (double(__thiscall*)(void*, DWORD * MapCoords))(0x0078D960);
};

struct GSiegeWeaponFlagInfo {

	DWORD GetFlagIcon = 452;// 0x1C4;

};


struct GSubState_Villager {
	DWORD GetVillager = 0x10;
};

struct GCamera {
	DWORD GetHandIcon = 0x27C;
	DWORD GetZoomer3D = 0x18C; //lea
};

struct GHandIcon {
	DWORD SetHandIconTextState = 0x0AC;
};


struct GBuildingPlacementWall {
	DWORD GetObject3D = 0x22C;
	DWORD GetLH3DWallBuildData = 0x1B0;
	DWORD GetTown = 0x0D4;
};

struct GWallSegmentContainer {
	DWORD GetGateHouse = 0x44;
	DWORD GetLH3DWallBuildData = 0x78; //lea
	DWORD GetTown = 0x40;
};

struct GWallBuildingData {
	DWORD GetTribeType = 0x28;
};

struct GLH3DWallBuildData {
	DWORD GetTribeType = 0x28;
};

struct GMorphable {
	DWORD GetAlignment = 0x0A0;
};

struct GSpellSeed {
	DWORD GetPlayer = 0x0E4;
};

struct GGameThingWithPos {
	DWORD GetGameThing = 0x10;

	inline static bool(__thiscall* IsInScript)(void*) = (bool(__thiscall*)(void*))(0x00420950);
	inline static int(__thiscall* SetIndestructable)(void*, bool Case) = (int(__thiscall*)(void*, bool Case))(0x004F7D40);
	inline static void(__thiscall* SetPosLHPoint)(void*, void* lhPoint) = (void(__thiscall*)(void*, void* lhPoint))(0x004F7A80);
	inline static int(__thiscall* SetPos_callvir)(void*, void* mapCoords) = (int(__thiscall*)(void*, void* mapCoords))(0x004F7AE0);
	inline static void(__thiscall* SetPos)(void*, void* mapCoords) = (void(__thiscall*)(void*, void* mapCoords))(0x004F98D0);
	inline static char(__thiscall* ResolveLoad)(void*) = (char(__thiscall*)(void*))(0x004F7CF0);
	inline static int(__thiscall* ToBeDeleted)(void*) = (int(__thiscall*)(void*))(0x004F78F0);
	inline static GGameThingWithPos* (__thiscall* GetAtPosition)(void* Soldier, int OffsetNumber) = (GGameThingWithPos * (__thiscall*)(void* Soldier, int OffsetNumber))(0x0043DC30);
	inline static GLHPoint* (__thiscall* GetLHPointPos)(void*, void* lhPoint) = (GLHPoint * (__thiscall*)(void*, void* lhPoint))(0x00420930);
	inline static bool(__thiscall* GameThing__IsAvailable)(void*) = (bool(__thiscall*)(void*))(0x00420910);
	inline static DWORD(__cdecl* GameThing__GetClassSerialiser)(void*) = (DWORD(__cdecl*)(void*))(0x004F7870);
	inline static DWORD(__cdecl* GetSerialisableClass)(void*) = (DWORD(__cdecl*)(void*))(0x004F9940);
};

struct GLHRefString {
	inline static char* (__thiscall* StringFromLHRefString)(void* LHRefString, void* LHRefStringData) = (char* (__thiscall*)(void* LHRefString, void* LHRefStringData))(0x009A7BE0);
	inline static DWORD(__thiscall* LHRefString_tilda_)(void* LHRefString) = (DWORD(__thiscall*)(void* LHRefString))(0x009A7EB0);
	inline static char* (__thiscall* GetString)(void* LHRefString) = (char* (__thiscall*)(void* LHRefString))(0x009A7C60);
	inline static DWORD(__thiscall* Operator)(void* LHRefString, void* Name) = (DWORD(__thiscall*)(void* LHRefString, void* Name))(0x009A7ED0);
	inline static void* (__thiscall* LHRefStringInit)(void* LHRefString, const char* LHRefString2) = (void* (__thiscall*)(void* LHRefString, const char* LHRefString2))(0x009A7E40);
};

struct GMenuPane {
	DWORD SetControlLabel = 0x84;
	DWORD GetControlButton = 0x6C;
	DWORD GetText = 0x5C;
	DWORD GetXCood1 = 0x4;
	DWORD GetYCood1 = 0x8;
	DWORD GetXCood2 = 0x0C;
	DWORD GetYCood2 = 0x10;
	struct GMenuControlButton {
		DWORD SetText = 0x24;
	};
};

struct GBWMusicType {
	DWORD GetGameThing = 0x8;
};

//struct GPathCreator {
//	DWORD GetGameRoothPath = 0x4;
//	DWORD GetCurrentPath = 0x4A8; //lea
//	DWORD GetCompletePath = 0x10;
//};

//static function field
static signed int* (*game_main)() = (signed int* (*)())(0x00611700);


#endif
