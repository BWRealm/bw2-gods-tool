#pragma once

// Win32 layouts. Offsets are part of the game ABI. Validate them in the native fixture.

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
};

struct GMapCoords {
	float GetWholeXCoords;
	float GetWholeZCoords;
	float GetWholeYCoords;

	inline static GMapCoords*(__thiscall* LHPointToMapCoords)(void*, void*) =
	    (GMapCoords * (__thiscall*)(void*, void*))(0x006E79D0);
};

struct GHelpSystem {
	char padding1[0x1C];
	int isGamePaused;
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

	inline static GPlayer*(__thiscall* GetPlayer)(void* GGame, int PLAYER_NUMBER) =
	    (GPlayer * (__thiscall*)(void* GGame, int PLAYER_NUMBER))(0x005F75C0);

	inline static bool(__thiscall* SetDebugGathering)(void* GGame, bool isEnabled) =
	    (bool(__thiscall*)(void* GGame, bool isEnabled))(0x005F7830);

	inline static void(__thiscall* ForceNeedUpdateInfluence)(void* GGame) =
	    (void(__thiscall*)(void* GGame))(0x005F7C80);

	inline static GCreature*(__thiscall* SaveMyCreature)(void* GGame) =
	    (GCreature * (__thiscall*)(void* GGame))(0x005F8E90);
	inline static void(__thiscall* StartPlaygroundGame)(void* GGame, const CHAR* mapName) =
	    (void(__thiscall*)(void* GGame, const CHAR* mapName))(0x005F9F60);
};

struct GPlayer {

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

	inline static GHandMachine*(__cdecl* GetRenderHand)() = (GHandMachine * (__cdecl*)())(0x005B6B30);

	inline static void(__thiscall* AlignmentSwoopAllOwnedTowns)(void* Player) =
	    (void(__thiscall*)(void* Player))(0x005B7880);

	inline static GInterface*(__thiscall* GetRealInterface)(void* GPlayer, int PLAYER_NUMBER) =
	    (GInterface * (__thiscall*)(void* GPlayer, int PLAYER_NUMBER))(0x005B7220);

	inline static int(__thiscall* SetTribeType)(void* GPlayer, int TRIBE_INFO) =
	    (int(__thiscall*)(void* GPlayer, int TRIBE_INFO))(0x005B7610);
	inline static void(__thiscall* SetMana)(void* GPlayer,
	                                        float amount) = (void(__thiscall*)(void* GPlayer,
	                                                                           float amount))(0x005B8830);
	inline static int(__thiscall* SetCreature)(void* GPlayer, GCreature* GCreature) =
	    (int(__thiscall*)(void* GPlayer, GCreature* GCreature))(0x005B90D0);

	inline static int(__thiscall* RemoveFromCurrency)(void* GPlayer, int Amount, int SameAmount) =
	    (int(__thiscall*)(void* GPlayer, int Amount, int SameAmount))(0x005BAE00);
	inline static void(__thiscall* AddToCurrency)(void* GPlayer, int,
	                                              int) = (void(__thiscall*)(void* GPlayer, int,
	                                                                        int))(0x005BAD50);

	inline static int(__cdecl* AdjustCurrency)(int, int) = (int(__cdecl*)(int, int))(0x00569300);
};

struct GTownStatus {
	char padding1[4];
	char padding2[4];
	char padding3[4];
	char padding4[4];
	char padding5[4];
	GPlayer* getPrevOwner;
	GPlayer* getOwner;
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

	inline static GTown*(__thiscall* RemoveStructureFromTown)(void* GTown, void* MultimapFixed) =
	    (GTown * (__thiscall*)(void* GTown, void* MultimapFixed))(0x00780760);
	inline static GTown*(__thiscall* AddStructureToTown)(void* GTown, void* MultimapFixed) =
	    (GTown * (__thiscall*)(void* GTown, void* MultimapFixed))(0x007806B0);

	inline static bool(__thiscall* AddVillagerToTown)(void* GTown, void* GVillager) =
	    (bool(__thiscall*)(void* GTown, void* GVillager))(0x0077D330);

	inline static void(__thiscall* RecreateAllArmouryFlags)(void* GTow) =
	    (void(__thiscall*)(void* GTow))(0x0077D1B0);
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

	inline static unsigned __int8(__thiscall* UpdateBeamColour)(void* _this) =
	    (unsigned __int8(__thiscall*)(void* _this))(0x007898E0);

	inline static GTownCenter*(__cdecl* Create)(void* TownCentre, void* MapCoords, int ABODE_INFO, void* Town,
	                                            float a5, int a6, char a7, int TownCenterType) =
	    (GTownCenter * (__cdecl*)(void* TownCentre, void* MapCoords, int ABODE_INFO, void* Town, float a5,
	                              int a6, char a7, int TownCenterType))(0x0078A730);
};

struct GTownStats {};

struct GTownJobManager {};

struct GTownImpressiveness {
	char padding1[52];
	int setImpressiveness;
	DWORD isOverWritten;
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

	inline static int(__thiscall* ToBeDeleted)(void* GVisualEffect) =
	    (int(__thiscall*)(void* GVisualEffect))(0x007D36A0);
	inline static GVisualEffect*(__cdecl* Create)(int VISUAL_EFFECT_INFO, bool cCase) =
	    (GVisualEffect * (__cdecl*)(int VISUAL_EFFECT_INFO, bool cCase))(0x007D2EC0);

	inline static GVisualEffect*(__cdecl* RequestPlacedRunning)(int VISUAL_EFFECT_TYPE, void* LHPoint,
	                                                            int SCALE, float DURATION) =
	    (GVisualEffect *
	     (__cdecl*)(int VISUAL_EFFECT_TYPE, void* LHPoint, int SCALE, float DURATION))(0x007D3C20);
};

struct GPlatoon {
	char padding1[6];
	DWORD getGameThingIsAvailable;
	char padding2[2];
	int getFormationType; // FORMATION_INFO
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
	int getPlatoonInfoEnum; // PLATOON_INFO_ENUM
	char padding14[648 - 628 - 4];
	DWORD IsPointLightActive;
	char padding15[656 - 648 - 4];
	GPlatoon* findNext;

	inline static int(__thiscall* SetPlayer)(void* GPlatoon,
	                                         void* GPlayer) = (int(__thiscall*)(void* GPlatoon,
	                                                                            void* GPlayer))(0x00420A70);

	inline static GPlatoon*(__cdecl* Create)(void* GMapCoords, int TRIBE_INFO, int ArmyThis) =
	    (GPlatoon * (__cdecl*)(void* GMapCoords, int TRIBE_INFO, int ArmyThis))(0x0042C850);
};

struct GPlatoonInfo {};

struct GArmyUtils {

	inline static GPlatoon*(__cdecl* CreateSiegeWeapon)(void* MapCoords, float SiegeLevel, void* GPlayer,
	                                                    void* Town) =
	    (GPlatoon * (__cdecl*)(void* MapCoords, float SiegeLevel, void* GPlayer, void* Town))(0x0040E350);
	inline static GPlatoon*(__cdecl* CreateUsefulPlatoon)(void* MapCoords, int PLATOON_INFO, int TRIBE_INFO,
	                                                      int Size, void* Town) =
	    (GPlatoon *
	     (__cdecl*)(void* MapCoords, int PLATOON_INFO, int TRIBE_INFO, int Size, void* Town))(0x0040DCE0);
};

struct GArmy {

	inline static int(__stdcall* Create)() = (int(__stdcall*)())(0x00401DC0);
};

struct GPlatoonStats {
	char padding1[20];
	int getNumberOfAgentsMarching;
};

struct GFormationMovement {
	char padding1[56];
	DWORD getAgentContainer;
	char padding2[120 - 60 - 4];
	int getFormation;
};

struct GFormationAgentContainer {
	char padding1[16 - 4];
	DWORD GetGameThing;
	char padding2[32 - 16 - 4];
	int getSize;
};

struct GGAudioObjectAtmos {
	char padding1[4];
	DWORD setObject;
	char padding2[148 - sizeof(setObject) - sizeof(padding1)];
	int setGain;
	char padding3[164 - 148 - sizeof(setGain)];
	bool setEnabled;
};

struct GVisualBase {
	char padding1[9];
	int isHandOver;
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

	inline static GPlayer*(__thiscall* GetPlayer)(void*) = (GPlayer * (__thiscall*)(void*))(0x00663140);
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

	inline static GTown*(__thiscall* GetTownUnderHand)(void* GInterface) =
	    (GTown * (__thiscall*)(void* GInterface))(0x0065FC20);
};

struct GInterfaceCollisionData {
	char padding1[84];
	DWORD_PTR getObjectA;
	char padding2[592 - 84 - sizeof(getObjectA)];
	DWORD_PTR getCollide;

	inline static GObject*(__thiscall* GetObjectA)(void* GInterfaceCollisionData) =
	    (GObject * (__thiscall*)(void* GInterfaceCollisionData))(0x0066F420);
};

struct GWorkShop {
	char padding1[564];
	GWorkShop* getNext;
	GArmyFlag* setFlag;

	inline static void(__thiscall* RecreateFlags)(void* WorkShop) =
	    (void(__thiscall*)(void* WorkShop))(0x00832000);
};

struct GArmoury {
	char padding1[564];
	GArmoury* getNext;
	char padding2[580 - sizeof(padding1) - sizeof(getNext)];
	GArmyFlag* GArmyFlag;

	inline static GArmoury*(__thiscall* RecreateFlags)(void* Armoury) =
	    (GArmoury * (__thiscall*)(void* Armoury))(0x00817EA0);
};

struct GCreature {
	char padding1[688];
	GCreaturePhysical* GCreaturePhysical;
	GCreatureMental* GCreatureMental;
	GCreatureEmotional* GCreatureEmotional;
	GAlignment* GAlignment;
	char padding2[700 - sizeof(GAlignment)];
	GPlayer* setPlayer;

	inline static DWORD(__thiscall* FinishActionUnsuccessfullyEx)(void* Creature, const char* Message, int,
	                                                              int) =
	    (DWORD(__thiscall*)(void* Creature, const char* Message, int, int))(0x0045F4A0);

	inline static void(__thiscall* SetFizz)(void* Creature, float a3, float a4,
	                                        bool Case) = (void(__thiscall*)(void* Creature, float a3,
	                                                                        float a4, bool Case))(0x00455B90);
	inline static GMobileStatic*(__thiscall* GetToy)(void* Creature, int ToyID) =
	    (GMobileStatic * (__thiscall*)(void* Creature, int ToyID))(0x00458810);

	inline static void(__thiscall* SetCurrentScriptTransitionalAttributeValue)(void* _Creature,
	                                                                           int transitionType,
	                                                                           float transitionAmount) =
	    (void(__thiscall*)(void* _Creature, int transitionType, float transitionAmount))(0x00457B80);
	inline static int(__thiscall* SetPlayer)(void* _Creature,
	                                         void* Player) = (int(__thiscall*)(void* _Creature,
	                                                                           void* Player))(0x004597B0);
	inline static GCreature*(__cdecl* Create)(void* MapCoords, void* CreatureInfo, void* CreaturesPlayer,
	                                          void* PlayersCreature) =
	    (GCreature * (__cdecl*)(void* MapCoords, void* CreatureInfo, void* CreaturesPlayer,
	                            void* PlayersCreature))(0x00460A60);
	inline static void(__fastcall* ToBeDeleted)(void* Creature) =
	    (void(__fastcall*)(void* Creature))(0x00459020);

	inline static void(__thiscall* ForceActivityAndForceAction)(
	    void* Creature, int a1, int a2, int a3, void* CreatureMental, int a5, int a6, int a7,
	    int a8) = (void(__thiscall*)(void* Creature, int a1, int a2, int a3, void* CreatureMental, int a5,
	                                 int a6, int a7, int a8))(0x00487E30);
	inline static int(__thiscall* StopWhatIAmDoing)(void* Creature, int a2,
	                                                int a3) = (int(__thiscall*)(void* Creature, int a2,
	                                                                            int a3))(0x0045E0D0);
};

struct GRand {};

struct GCreatureSubActionAgenda {};

struct GCreaturePlan {
	char padding1[0x60];
	GCreatureSubActionAgenda GCreatureSubActionAgenda;

	inline static int(__thiscall* Clear)(void* GCreaturePlan) =
	    (int(__thiscall*)(void* GCreaturePlan))(0x004B9470);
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

	inline static GCreatureDesires*(__thiscall* SetToZero)(void*) = (GCreatureDesires *
	                                                                 (__thiscall*)(void*))(0x0049D9E0);
};

struct GCreaturePhysical {
	char padding1[12];
	GLH3DCreature* GLH3DCreature;
	char padding2[76 - sizeof(padding1) - sizeof(GLH3DCreature)];
	GCreatureStats* GCreatureStats;

	inline static int(__thiscall* SetHealth)(void* GCreaturePhysical,
	                                         float Health) = (int(__thiscall*)(void* GCreaturePhysical,
	                                                                           float Health))(0x004B34E0);
	inline static void(__thiscall* SetEnergy)(void* GCreaturePhysical,
	                                          float Energy) = (void(__thiscall*)(void* GCreaturePhysical,
	                                                                             float Energy))(0x004B3500);

	inline static float(__thiscall* GetHealth)(void* GCreaturePhysical) =
	    (float(__thiscall*)(void* GCreaturePhysical))(0x004B3380);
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
};

struct GCreatureEmotional {
	char padding1[116];
	float getAnger;
	char padding2[148 - sizeof(padding1) - sizeof(getAnger)];
	float getFear;
	char padding3[180 - 148 - sizeof(getFear)];
	float getBoredom;
};

struct GLH3DCreature {
	char padding1[276];
	float getHairLength;
	char padding2[664 - sizeof(getHairLength) - sizeof(padding1)];

	inline static void(__thiscall* SetHairLength)(void* GLH3DCreature, float HairLength, bool Switch) =
	    (void(__thiscall*)(void* GLH3DCreature, float HairLength, bool Switch))(0x00471B30);

	inline static float(__thiscall* GetHairLength)(void* GLH3DCreature) =
	    (float(__thiscall*)(void* GLH3DCreature))(0x00471B10);
};

struct GCreatureMental {
	char padding1[8];
	GCreatureDesires* GCreatureDesires;
	char padding2[2828 - sizeof(padding1) - sizeof(GCreatureDesires)];
	GCreaturePlan* GCreaturePlan;
};

struct GMobileStatic {
	char gap0[64];
	DWORD* pdword40;
	BYTE gap44[20];
	GObject3D* GObject3D;
};

struct GBW3dcore {
	char padding1[0x7CC];
	DWORD getDeviceDiag;
};

struct GMicroClimate {
	char padding1[148];
	GLHPoint* GLHPoint;
	char padding2[184 - sizeof(padding1) - sizeof(GLHPoint)];
	float setHeightOffGround;
	char padding3[216 - 184 - sizeof(setHeightOffGround)];
	float setDuration;
	float setLightningStrike;

	inline static GMicroClimate*(__cdecl* Create)(void*, void*, int a3, float a4, int a5) =
	    (GMicroClimate * (__cdecl*)(void*, void*, int a3, float a4, int a5))(0x007AC840);
	inline static void(__thiscall* SetRecommendedHeight)(void* GMicroClimate) =
	    (void(__thiscall*)(void* GMicroClimate))(0x007AADF0);
	inline static void(__thiscall* SetPos)(void* GMicroClimate, void* LHPoint,
	                                       bool Case) = (void(__thiscall*)(void* GMicroClimate, void* LHPoint,
	                                                                       bool Case))(0x007AA010);
	inline static void(__thiscall* LightningStrike)(void* GMicroClimate, void*,
	                                                float) = (void(__thiscall*)(void* GMicroClimate, void*,
	                                                                            float))(0x007AC000);
	inline static float*(__thiscall* CloseDown)(void* GMicroClimate, float* Duration) =
	    (float*(__thiscall*)(void* GMicroClimate, float* Duration))(0x007A8AC0);
	inline static int(__thiscall* ToBeDeleted)(void* GMicroClimate) =
	    (int(__thiscall*)(void* GMicroClimate))(0x007A9EB0);

	inline static int(__thiscall* SetNumberOfPoints)(void* GMicroClimate, int PointCount) =
	    (int(__thiscall*)(void* GMicroClimate, int PointCount))(0x007A8BA0);
	inline static int(__thiscall* SetStorm)(void* GMicroClimate,
	                                        float) = (int(__thiscall*)(void* GMicroClimate,
	                                                                   float))(0x007A8E70);

	inline static int(__thiscall* SetOverCast)(void* GMicroClimate,
	                                           float) = (int(__thiscall*)(void* GMicroClimate,
	                                                                      float))(0x007A8DD0);
	inline static int(__thiscall* SetPrecipitation)(void* GMicroClimate, bool IsRain, bool IsSnow,
	                                                float Probability) =
	    (int(__thiscall*)(void* GMicroClimate, bool IsRain, bool IsSnow, float Probability))(0x007A9070);
};

struct GGMenuSystem {};

struct GLandAlignment {
	inline static float* currentTime = reinterpret_cast<float*>(0x0171AA70);
};

struct GVillagerInfo {
	char padding1[0x2C4];
	int getSex;
};

struct GStateStack {};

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

	inline static int(__thiscall* ToBeDeleted)(void* Villager) =
	    (int(__thiscall*)(void* Villager))(0x00683570);
	inline static double(__thiscall* SetTopState)(void* Villager, int VILLAGER_SUBSTATE, int Case) =
	    (double(__thiscall*)(void* Villager, int VILLAGER_SUBSTATE, int Case))(0x006824D0);
};

struct GSubState {};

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

	char paddingFinal[100000];
	bool setUndead;

	inline static int(__thiscall* DecideWhatToDo)(void* Villager) =
	    (int(__thiscall*)(void* Villager))(0x006B5670);

	inline static GPlayer*(__thiscall* GetPlayer)(void* Villager) =
	    (GPlayer * (__thiscall*)(void* Villager))(0x0068F5A0);
	inline static int(__thiscall* ToBeDeleted)(void* Villager) =
	    (int(__thiscall*)(void* Villager))(0x00692220);
	inline static int(__thiscall* SetToZero)(void* Villager) = (int(__thiscall*)(void* Villager))(0x00691E50);

	inline static GVillager*(__cdecl* Create)(void* MapCoords, int VILLAGER_INFO, unsigned int AGE,
	                                          int isSkeleton) =
	    (GVillager *
	     (__cdecl*)(void* MapCoords, int VILLAGER_INFO, unsigned int AGE, int isSkeleton))(0x00694220);

	inline static char(__thiscall* ResetStateStack)(void* Villager,
	                                                int Switch) = (char(__thiscall*)(void* Villager,
	                                                                                 int Switch))(0x0068E700);
};

struct GScript {

	char padding1[0x8C];
	GTown* getTown;

	inline static DWORD_PTR(__cdecl* CreateScriptThing)(void* GLHPoint, int SCRIPT_OBJECT_TYPE, int INFO,
	                                                    float angle, int scale) =
	    (DWORD_PTR(__cdecl*)(void* GLHPoint, int SCRIPT_OBJECT_TYPE, int INFO, float angle,
	                         int scale))(0x0072E7D0);
};

struct GAbode {
	char padding1[8];
	GAbode* getNext;
	char padding2[16 - sizeof(getNext) - sizeof(padding1)];
	GMapCoords* getGMapCoords;
	char paddin3[60 - 16 - sizeof(getGMapCoords)];

	GAbodeInfo* getGAbodeInfo;
	char padding4[448 - sizeof(getGAbodeInfo)];
	GTown* getGTown;
	GVillager* getGVillager;
	GTownJobManager* getGTownJobManager;
	char padding5[540 - 456 - sizeof(getGVillager)];
	int getTribeType;

	inline static int(__thiscall* MarkForUnbuild)(void*, bool, bool shouldPlayDemolishSound) =
	    (int(__thiscall*)(void*, bool, bool shouldPlayDemolishSound))(0x008133B0);

	inline static GAbode*(__thiscall* GetPlayer)(void* GAbode) = (GAbode *
	                                                              (__thiscall*)(void* GAbode))(0x0080ED70);
};

struct GAbodeInfo {
	char padding1[20];
	GAbode* getGAbode;
	char padding2[484 - 20 - sizeof(padding1)];
	int getAbodeType;
	int getAbodeNumber;
};

struct GHandMachine {
	char padding0[0x10];
	GInterfaceCollisionData* getGInterfaceCollisionData;
	char padding1[40 - 0x10 - sizeof(getGInterfaceCollisionData)];
	GMorphable* GMorphable;
	GLHPoint getGLHPoint;
	char padding2[620 - 44 - sizeof(getGLHPoint)];
	GObject* GObject;

	inline static GLHPoint*(__thiscall* GetPosition)(void* GHandMachine) =
	    (GLHPoint * (__thiscall*)(void* HandMachine))(0x00665C20);
};

struct GLHScreen {
	char padding1[0x64];
	int windowedMode;
	char padding2[0x01D73160 - sizeof(windowedMode) - sizeof(padding1)];
	GLHScreen* lhScreen;

	inline static DWORD RunInMSWindow_int__currently_changing_mode = 0x01D7A220;

	inline static int(__thiscall* RunInMSWindow)(void* LHScreen, bool IsFullScreen) =
	    (int(__thiscall*)(void* LHScreen, bool IsFullScreen))(0x009A9C30);
};

struct GObject {
	char padding1[64];
	DWORD getInfo;
	char padding2[132 - 64 - sizeof(getInfo)];
	GLHRefString* getLHRefstring;
	char padding3[332 - 132 - sizeof(getLHRefstring)];
	float getFixedBuildPercentage;

	struct GInfo {
		DWORD GetType = 16; // 0x10;
	};

	inline static int(__thiscall* GetType)(void*) = (int(__thiscall*)(void*))(0x004FEB80);

	inline static int(__thiscall* ToBeDeleted)(void* Object) = (int(__thiscall*)(void* Object))(0x004FFB00);
	inline static GObject3D*(__thiscall* GetObject3D)(void* Object) =
	    (GObject3D * (__thiscall*)(void* Object))(0x004FB0C0);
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

	inline static void(__thiscall* SetPosYScale)(void* Object3D, void* LHPoint, float,
	                                             float) = (void(__thiscall*)(void* Object3D, void* LHPoint,
	                                                                         float, float))(0x00839D90);

	inline static void(__thiscall* SetPosition)(void* Object3D, void* LHPoint) =
	    (void(__thiscall*)(void* Object3D, void* LHPoint))(0x00839D00);

	inline static GLHPoint*(__thiscall* GetPosition)(void* ThisObject) =
	    (GLHPoint * (__thiscall*)(void* ThisObject))(0x008385F0);
	inline static void(__cdecl* Create)(int a1, ...) = (void(__cdecl*)(int a1, ...))(0x0083AB00);
};

struct GAmbientAnimal {};

struct GLH3DAnimPlayer {

	DWORD GetLHRefString = 0x0CC; // lea
	DWORD IsImmediate = 0x0D0;
	DWORD GetAnimationSystem = 0x8; // lea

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

	inline static int(__thiscall* ToBeDeleted)(void* ArmyFlag) =
	    (int(__thiscall*)(void* ArmyFlag))(0x004057B0);
	inline static DWORD(__thiscall* GetPlayer)(void* ArmyFlag) =
	    (DWORD(__thiscall*)(void* ArmyFlag))(0x00403720);

	struct GArmyFlagInfo {

		DWORD FlagType = 0x254; // Melee or Range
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

	inline static DWORD(__cdecl* Create)(void* siegeWeaponFlag) =
	    (DWORD(__cdecl*)(void* siegeWeaponFlag))(0x0044FBA0);
};

struct GSiegeWeapon {
	inline static DWORD(__cdecl* Create)(void*, DWORD* MapCoords,
	                                     int LEVEL) = (DWORD(__cdecl*)(void*, DWORD* MapCoords,
	                                                                   int LEVEL))(0x004480F0);
};

struct GVillagerInteractionManager {};

struct GArmyFlagBase {

	char padding1[300];
	GVisualEffect* getVisualEffect;
	float visualEffectDuration;
};

struct GFixed {

	DWORD GetVillagerInteractionManager = 0x1B8;
};

struct GSettings {

	DWORD SetQuestDirectory = 0x8; // lea
	DWORD SetMapFile = 0x210;      // lea
	DWORD GetEnums = 0x10C;        // lea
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

	inline static GPlayer*(__thiscall* GetPlayer)(void*) = (GPlayer * (__thiscall*)(void*))(0x0078D050);

	inline static int(__thiscall* ToBeDeleted)(void*) = (int(__thiscall*)(void*))(0x0078DD10);
};

struct GSiegeWeaponFlagInfo {

	DWORD GetFlagIcon = 452; // 0x1C4;
};

struct GSubState_Villager {
	DWORD GetVillager = 0x10;
};

struct GCamera {
	DWORD GetHandIcon = 0x27C;
	DWORD GetZoomer3D = 0x18C; // lea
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
	DWORD GetLH3DWallBuildData = 0x78; // lea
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

	inline static void(__thiscall* SetPos)(void*, void* mapCoords) =
	    (void(__thiscall*)(void*, void* mapCoords))(0x004F98D0);

	inline static int(__thiscall* ToBeDeleted)(void*) = (int(__thiscall*)(void*))(0x004F78F0);
};

struct GLHRefString {};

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
