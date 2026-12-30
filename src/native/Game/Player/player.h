#pragma once

#include "pch.h"

#include "Game/Creature/creature.h"
class Player :
    public Creature, public CameraShakeBean
{
public:
    /*global variables*/
    Creature* myCreaturePtr = &myCreature;
    GameEntity myGamePtr = 0x019503C8;
    GameEntity myLHScreenPtr = 0x01D7A220;
    float alignment, mana, impressiveness, freezedTime;
    int tribeType;
    int townPopulation, townTechLevel, totalPlatoon;
    bool isTimeFreezed = false;

    /*methods*/
    virtual void __thiscall Process();
    GPlayer* __thiscall GetPlayer();

protected:
    /*methods*/
    GInterface* __thiscall GetRealInterface();
private:
    /*global variables*/
    float thunderDustScale = 2.0f;
    float stormDuration = 1.0f;

    /*methods*/
    GameEntity lhListheadTownPtr = 0x004E12AC;
    GameEntity* playerColourArr = (GameEntity*)(0x00D9B4D4);
    void __thiscall SetAlignment(GPlayer* player);
    void __thiscall SetMana(GPlayer* player);
    void __thiscall SetTribeType(GPlayer* player);
    void __thiscall SetTribute(GPlayer* player);
    void __thiscall SwapCreature(GPlayer* player);
    void __thiscall SetColour();
    void __thiscall SetStats(GPlayer* player, int cheatType);
    void __thiscall SetImpressiveness(GPlayer* player);
    void __thiscall SubstateTriggerGlobalBirth();
    void __thiscall SetGlobalInfluence();
    void __thiscall GetStats(GPlayer* player, int cheatType);
    void __thiscall SwitchSoldierGender();
    void __thiscall RemoveWonderCharge();
    void __thiscall HaltMineDepletion();
    void __thiscall SetInfiniteResource();
    void __thiscall HideBanners();
    void __thiscall CreateArmyThing(GPlayer* player);
    void __thiscall SetInitialLevelOfPlayerArmyThing();
    void __thiscall SetThorPower(GPlayer* player);
    void __thiscall FreezeGameTime();
};
extern Player myPlayer;
extern Player* myPlayerPtr;

namespace PLAYER {

    enum CHEAT_INFO {

        FIRST,
        ENABLED,
        LOCKED,
        ALIGNMENT,
        MANA,
        IMPRESSIVENESS,
        TRIBUTE,
        TRIBE_TYPE,
        COLOUR,
        CONST_BIRTH,
        GLOBAL_INFLUENCE,
        SHAPED_ROADS,
        FEMALE_SOLDIER,
        NO_WONDER_CHARGE,
        INF_MINE,
        INF_RESOURCE_PILE,
        NO_FLAG,
        CREATURE_TYPE,
        CREATE_ARMY_THING,
        SET_GLOBAL_ARMY_LEVEL,
        START_PLAYGROUND_GAME,
        STATS_TOWN_POPULATION,
        STATS_TOWN_TECHLEVEL,
        STATS_ARMY_POPULATION,
        THOR_POWER,
        CREATE_GAME_ENTITY,
        WINDOWED_MODE,
        FREEZE_TIME,
        VISUAL_EFFECT,

        CHEAT_LAST,

        CHEAT_STATE = 0,
        DISABLED = 0,
        AMOUNT = 1,
    };

    enum PLATOON_INFO {

        AT_TOWN,
        UNDER_HAND,

        MELEE_XP_LEVEL = 0,
        RANGED_XP_LEVEL,
        SIEGE_XP_LEVEL,
        EXPERIENCE_TYPE,
        EXPERIENCE_AMOUNT,

        PLAYER_INFO = 0,
        ARMY_UNIT_TYPE,
        ARMY_UNIT_TYPE_SIZE,
        ARMY_UNIT_TYPE_GENERATION_POINT,
        ARMY_UNIT_TYPE_LAST,
    };
}
