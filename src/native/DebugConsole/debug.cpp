#include "pch.h"

void __cdecl ClearScreen() {
    COORD cursorPosition;	cursorPosition.X = 0;	cursorPosition.Y = 0;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);
    DWORD prev_mode;
    GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &prev_mode);
    SetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), ENABLE_EXTENDED_FLAGS | (prev_mode & ~ENABLE_QUICK_EDIT_MODE));
}

void __thiscall Mods::DebugMode() {

    printf("---------------------\n");
    printf("-----Debug Panel-----\n");
    printf("---------------------\n");
    printf("Elapsed Time:%f Seconds\n", double(myModPtr->clockCurrent = clock() - myModPtr->clockBegin) / CLOCKS_PER_SEC);
    printf("Process Attached to:%s\n", fileName);
    printf("Detours:%s\n", myModPtr->checkDetours ? "Detours are good..." : "Detours are not working, something is wrong!");
    printf("Key Shortcuts:%s\n", HOTKEYS ? "on " : "off");

    printf("---------------------\n");
    printf("----Player Cheats----\n");
    printf("---------------------\n");
    printf("Alignment:%f\n", myModPtr->myPlayerPtr->alignment);
    printf("Mana:%f\n", myModPtr->myPlayerPtr->mana);
    printf("Impressiveness:%f\n", myModPtr->myPlayerPtr->impressiveness);
    printf("Tribe Type:%i\n", (int)myModPtr->myPlayerPtr->tribeType);
    printf("Custom Land Name:%s\n", P_LAND_NAME);

    printf("Last ChangedCreature Enum:%i\n", (int)P_CURRENT_STATE_TYPE[PLAYER::CHEAT_INFO::CREATURE_TYPE][PLAYER::CHEAT_INFO::AMOUNT]);
    printf("Tribute Amount:%f\n", (float)P_CURRENT_STATE_TYPE[PLAYER::CHEAT_INFO::TRIBUTE][PLAYER::CHEAT_INFO::AMOUNT]);
    printf("Player Impressiveness:%i                \n", (int)P_CURRENT_STATE_TYPE[PLAYER::CHEAT_INFO::IMPRESSIVENESS][PLAYER::CHEAT_INFO::AMOUNT]);
    printf("Baby Factory State:%s\n", P_CHEAT_TYPE[PLAYER::CHEAT_INFO::CONST_BIRTH][PLAYER::CHEAT_INFO::AMOUNT] ? "on " : "off");
    printf("Global Influence:%s\n", P_CHEAT_TYPE[PLAYER::CHEAT_INFO::GLOBAL_INFLUENCE][PLAYER::CHEAT_INFO::AMOUNT] ? "on " : "off");
    printf("Custom Shaped Roads:%s\n", P_CHEAT_TYPE[PLAYER::CHEAT_INFO::SHAPED_ROADS][PLAYER::CHEAT_INFO::AMOUNT] ? "on " : "off");
    printf("Wonder Without Charge:%s\n", P_CHEAT_TYPE[PLAYER::CHEAT_INFO::NO_WONDER_CHARGE][PLAYER::CHEAT_INFO::AMOUNT] ? "on " : "off");
    printf("Bottomless Mines:%s\n", P_CHEAT_TYPE[PLAYER::CHEAT_INFO::INF_MINE][PLAYER::CHEAT_INFO::AMOUNT] ? "on " : "off");
    printf("Infinite Resource Pile:%s\n", P_CHEAT_TYPE[PLAYER::CHEAT_INFO::INF_RESOURCE_PILE][PLAYER::CHEAT_INFO::AMOUNT] ? "on " : "off");
    printf("Hide Banners:%s\n", P_CHEAT_TYPE[PLAYER::CHEAT_INFO::NO_FLAG][PLAYER::CHEAT_INFO::AMOUNT] ? "on " : "off");

    printf("---------------------\n");
    printf("---Creature Cheats---\n");
    printf("---------------------\n");
    printf("Alignment:%f\n", myModPtr->myCreaturePtr->alignment);
    printf("Fatness:%f\n", myModPtr->myCreaturePtr->fatness);
    printf("Muscle:%f\n", myModPtr->myCreaturePtr->muscle);
    printf("Size:%f\n", myModPtr->myCreaturePtr->size);
    printf("Hair Length:%f\n", myModPtr->myCreaturePtr->hairLength);
    printf("Age:%f\n", myModPtr->myCreaturePtr->age);
    printf("Health:%f\n", myModPtr->myCreaturePtr->health);
    printf("Energy:%f\n", myModPtr->myCreaturePtr->energy);
    printf("Fear:%f\n", myModPtr->myCreaturePtr->fear);
    printf("Anger:%f\n", myModPtr->myCreaturePtr->anger);
    printf("Boredom:%f\n", myModPtr->myCreaturePtr->boredom);

    ClearScreen();
}
