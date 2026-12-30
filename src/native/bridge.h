#pragma once
#include <windows.h>
#include <detours.h>
#include <minidumpapiset.h>
#include <cmath>
#include <ctime>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include <algorithm>
#include "core/protocol.h"
#include "game_api/layout.h"
#include "game_api/functions.h"
#include "game_api/ids.h"
#include "runtime/memory.h"
#include "runtime/roads.h"

namespace bw2 {
using F = Feature;
void applyPlayer(GGame* game, GPlayer* player, Frame& frame);
void applyCreature(GCreature* creature, Frame& frame);
void applyWorld(GGame* game, GPlayer* player, Frame& frame);
void applyShortcuts(Frame& frame);
void resetPlayer(Frame& frame);
void setRoads(bool enabled);
void processTurn(GGame* game);
DWORD WINAPI initializeGame(void*);
} // namespace bw2
