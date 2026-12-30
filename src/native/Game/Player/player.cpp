#include "pch.h"

Player myPlayer;
Player* myPlayerPtr = &myPlayer;

GPlayer* __thiscall Player::GetPlayer() {

	return GGame::GetPlayer(GGameInstance, 0);
}

void __thiscall Player::SetAlignment(GPlayer* player) {

	GAlignment* playerAlignment = player->GAlignment;
	GAlignment__CrudeSet(playerAlignment, (float)P_CHEAT_TYPE[PLAYER::CHEAT_INFO::ALIGNMENT][PLAYER::CHEAT_INFO::AMOUNT]);
	if (P_CHEAT_TYPE[PLAYER::CHEAT_INFO::ALIGNMENT][PLAYER::CHEAT_INFO::CHEAT_STATE] == PLAYER::CHEAT_INFO::ENABLED) {
		GPlayer::AlignmentSwoopAllOwnedTowns(player);
	}
}

void __thiscall Player::SetMana(GPlayer* player) {

	GPlayer::SetMana(player, (float)P_CHEAT_TYPE[PLAYER::CHEAT_INFO::MANA][PLAYER::CHEAT_INFO::AMOUNT]);
}

void __thiscall Player::SetTribeType(GPlayer* player) {

	GPlayer::SetTribeType(player, (int)P_CHEAT_TYPE[PLAYER::CHEAT_INFO::TRIBE_TYPE][PLAYER::CHEAT_INFO::AMOUNT]);
	for (GTown* town = player->getGTown; town; town = town->getNextTown) {
		if (town) {
			for (GWorkShop* workShop = town->GWorkshop; workShop; workShop = workShop->getNext) {
				if (workShop)
					GWorkShop::RecreateFlags(workShop);
			}
			if (town->getNumberOfArmouries) {
				for (GArmoury* armoury = town->GArmoury; armoury; armoury = armoury->getNext) {
					if (armoury)
						GArmoury::RecreateFlags(armoury);
				}
			}
			//GTown::RecreateAllArmouryFlags(town);
		}
	}
}

void __thiscall Player::SetTribute(GPlayer* player) {

	int amount = (int)P_CHEAT_TYPE[PLAYER::CHEAT_INFO::TRIBUTE][PLAYER::CHEAT_INFO::AMOUNT];
	int adjustedCurrency = GPlayer::AdjustCurrency(amount, amount);
	if (amount >= 0)
		GPlayer::AddToCurrency(player, adjustedCurrency, adjustedCurrency);
	else
		GPlayer::RemoveFromCurrency(player, adjustedCurrency, adjustedCurrency);
}

GInterface* __thiscall Player::GetRealInterface() {

	GPlayer* player = this->GetPlayer();
	return GPlayer::GetRealInterface(player, 0);
}

void __thiscall Player::SwapCreature(GPlayer* player) {

	GMapCoords mapCoords;
	GLHPoint* lhPoint;
	GInterface* iface = this->GetRealInterface();
	if (iface) {

		lhPoint = GHandMachine::GetPosition(iface->getGHandMachine);
		GMapCoords::LHPointToMapCoords(&mapCoords, lhPoint);

		GCreature* currentCreature = player->getGCreature;
		if (currentCreature) {

			/*lhPoint = LH3DCreature__GetHeadPos(currentCreature->GCreaturePhysical->GLH3DCreature);
			MapCoords__LHPointToMapCoords(&mapCoords, lhPoint);*/

			for (int i = 0; i < 3; i++) {
				GMobileStatic* toy = GCreature::GetToy(currentCreature, i);
				if (toy) {
					MobileStatic__ToBeDeleted(toy);
				}
			}

			GCreatureMental* cMental = currentCreature->GCreatureMental;
			GCreaturePlan* cPlan = currentCreature->GCreatureMental->GCreaturePlan;

			GPlayer::SetCreature(player, 0);
			GCreature::StopWhatIAmDoing(currentCreature, 1, 1);
			GCreaturePlan::Clear(cPlan);
			GCreature::SetPlayer(currentCreature, 0);
			GCreatureDesires::SetToZero(&cMental->GCreatureDesires);
			GCreature::SetFizz(currentCreature, 1.0, 2.0, 1);
			GCreature::ToBeDeleted(currentCreature);
		}
		else {
			/*lhPoint = HandMachine__GetPosition(iface->GHandMachine);
			MapCoords__LHPointToMapCoords(&mapCoords, lhPoint);*/
		}
		if ((int)P_CHEAT_TYPE[PLAYER::CHEAT_INFO::CREATURE_TYPE][PLAYER::CHEAT_INFO::AMOUNT] < CREATURE_TYPE_LAST) {

			GCreature* newCreature = GCreature::Create(&mapCoords, (void*)(1164 * (int)P_CHEAT_TYPE[PLAYER::CHEAT_INFO::CREATURE_TYPE][PLAYER::CHEAT_INFO::AMOUNT] + 24762568),
				player, player);
			GGame::SaveMyCreature(GGameInstance);
		}
	}
}

void __thiscall Player::SetColour() {

	unsigned int colour = playerColourArr[(int)P_CHEAT_TYPE[PLAYER::CHEAT_INFO::COLOUR][PLAYER::CHEAT_INFO::AMOUNT]];
	if ((int)P_CHEAT_TYPE[PLAYER::CHEAT_INFO::COLOUR][PLAYER::CHEAT_INFO::AMOUNT] == 0) {
		playerColourArr[1] = 4294919750;
		playerColourArr[0] = colour = 4282908500;
	}
	else if ((int)P_CHEAT_TYPE[PLAYER::CHEAT_INFO::COLOUR][PLAYER::CHEAT_INFO::AMOUNT] == 1) {
		playerColourArr[1] = 4282908500;
		playerColourArr[0] = colour = 4294919750;
	}
	else {
		playerColourArr[1] = 4294919750;
		playerColourArr[0] = colour;
	}
	for (int playerId = 0; playerId < 7; playerId++) {
		GPlayer* player = GGame::GetPlayer(GGameInstance, playerId);
		if (player) {
			GTown* town;
			for (town = player->getGTown; town; town = town->getNextTown) {
				if (town) {
					GTownCenter* townCenter = town->getGTownCenter;
					if (townCenter) {
						GTownCenter::UpdateBeamColour(townCenter);
					}
				}
			}
		}
	}
}

void __thiscall Player::SetImpressiveness(GPlayer* player) {

	GTown* town = player->getGTown;
	if (town) {
		town->getImpressiveness = (float)P_CHEAT_TYPE[PLAYER::CHEAT_INFO::IMPRESSIVENESS][PLAYER::CHEAT_INFO::AMOUNT];
	}
}

void __thiscall Player::SubstateTriggerGlobalBirth() {

	if (P_CHEAT_TYPE[PLAYER::CHEAT_INFO::CONST_BIRTH][PLAYER::CHEAT_INFO::AMOUNT])
		assm::Patch_(0x0068E763, "\x66\x83\xBE\x26\x06\x00\x00\x01", 8);
	else
		assm::Patch_(0x0068E763, "\x66\x83\xBE\x26\x06\x00\x00\x00", 8);
}

void __thiscall Player::SetGlobalInfluence() {
	GGame::SetDebugGathering(GGameInstance, (bool)P_CHEAT_TYPE[PLAYER::CHEAT_INFO::GLOBAL_INFLUENCE][PLAYER::CHEAT_INFO::AMOUNT]);
}

void __thiscall Player::SwitchSoldierGender() {

	if (P_CHEAT_TYPE[PLAYER::CHEAT_INFO::FEMALE_SOLDIER][PLAYER::CHEAT_INFO::AMOUNT])
		assm::Patch_(0x0068EE43, "\x83\xF8\x00", 3);
	else
		assm::Patch_(0x0068EE43, "\x83\xF8\x01", 3);
}

void __thiscall Player::RemoveWonderCharge() {

	if (P_CHEAT_TYPE[PLAYER::CHEAT_INFO::NO_WONDER_CHARGE][PLAYER::CHEAT_INFO::AMOUNT])
		assm::Patch_(0x0081CE26, "\x0F\x2F\x86\x38\x02\x00\x00", 7);
	else
		assm::Patch_(0x0081CE26, "\x0F\x2F\x86\x34\x02\x00\x00", 7);
}

void __thiscall Player::SetInfiniteResource() {

	if (P_CHEAT_TYPE[PLAYER::CHEAT_INFO::INF_RESOURCE_PILE][PLAYER::CHEAT_INFO::AMOUNT]) {
		assm::Patch_(0x005C0D79, "\x90\x90", 2);
	}
	else {
		assm::Patch_(0x005C0D79, "\x2B\xC7", 2);
	}
}

void __thiscall Player::HaltMineDepletion() {

	if (P_CHEAT_TYPE[PLAYER::CHEAT_INFO::INF_MINE][PLAYER::CHEAT_INFO::AMOUNT])
		assm::Patch_(0X008252CA, "\x90\x90\x90\x90", 4);
	else
		assm::Patch_(0X008252CA, "\xF3\x0F\x5C\xC2", 4);
}

void __thiscall Player::HideBanners() {

	GameEntity FlagBase__DrawFlagsInWideScreen = 0x00D71498;
	if (P_CHEAT_TYPE[PLAYER::CHEAT_INFO::NO_FLAG][PLAYER::CHEAT_INFO::AMOUNT])
		*(bool*)FlagBase__DrawFlagsInWideScreen = false;
	else
		*(bool*)FlagBase__DrawFlagsInWideScreen = true;
}

inline void __thiscall Player::CreateArmyThing(GPlayer* player) {

	GInterface* iface = this->GetRealInterface();
	if (iface) {
		GTown* town = player->getGTown;
		GMapCoords mapCoords = town->GMapCoords;
		if (town) {
			if (P_ARMY_UNIT[PLAYER::PLATOON_INFO::ARMY_UNIT_TYPE_GENERATION_POINT] == PLAYER::PLATOON_INFO::AT_TOWN) {
				GTown* townUnderHand = GInterface::GetTownUnderHand(iface);
				if (townUnderHand) {
					mapCoords = townUnderHand->GMapCoords;
					mapCoords = *(GMapCoords*)GUtils__GetRandomPosAroundCircle(&mapCoords, &mapCoords, 25.0);
				}
			}
			else {
				GHandMachine* handMachine = iface->getGHandMachine;
				GLHPoint* lhHandPos = GHandMachine::GetPosition(handMachine);
				/*mapCoords = *(GMapCoords*)*/GMapCoords::LHPointToMapCoords(&mapCoords, lhHandPos);
			}
			GPlayer* platoonPlayer = GGame::GetPlayer(GGameInstance, (unsigned int)P_ARMY_UNIT[PLAYER::PLATOON_INFO::PLAYER_INFO]);
			if (P_ARMY_UNIT[PLAYER::PLATOON_INFO::ARMY_UNIT_TYPE] <= PLATOON_INFO_MONKS) {
				GPlatoon* platoon = GArmyUtils::CreateUsefulPlatoon(&mapCoords, (int)P_ARMY_UNIT[PLAYER::PLATOON_INFO::ARMY_UNIT_TYPE], TRIBE_TYPE_FIRST,
					(int)P_ARMY_UNIT[PLAYER::PLATOON_INFO::ARMY_UNIT_TYPE_SIZE], town);
				GPlatoon::SetPlayer(platoon, platoonPlayer);
			}
			else {
				GPlatoon* siegeWeapon = GArmyUtils::CreateSiegeWeapon(&mapCoords, TRIBE_TYPE_FIRST, platoonPlayer, town);
			}
		}
	}
}

void __thiscall Player::SetInitialLevelOfPlayerArmyThing() {

	int xpAmount = (int)P_ARMY_UNIT[PLAYER::PLATOON_INFO::EXPERIENCE_AMOUNT];
	switch ((int)P_ARMY_UNIT[PLAYER::PLATOON_INFO::EXPERIENCE_TYPE]) {
	case PLAYER::PLATOON_INFO::MELEE_XP_LEVEL:
		GGameInstance->setGlobalMeleeLevel = ARMY_UNIT_TYPE_MELEE_1 + xpAmount;
		break;
	case PLAYER::PLATOON_INFO::RANGED_XP_LEVEL:
		GGameInstance->setGlobalRangedLevel = ARMY_UNIT_TYPE_RANGED_1 + xpAmount;
		break;
	case PLAYER::PLATOON_INFO::SIEGE_XP_LEVEL:
		GGameInstance->setGlobalSiegeLevel = xpAmount;
		break;
	}
}

void __thiscall Player::SetThorPower(GPlayer* player) {

	SHORT lCtrl = GetAsyncKeyState(VK_LSHIFT);
	SHORT lClick = GetAsyncKeyState(VK_LBUTTON);

	if (lCtrl && (lClick & 0x8000)) {

		GVisualEffect* dustFx[3];
		GMapCoords mapCoords[2];

		GInterface* iface = this->GetRealInterface();
		if (iface) {
			GLHPoint* handPos = &iface->getGHandMachine->getGLHPoint;

			GMicroClimate* climate = GMicroClimate::Create(handPos, handPos, 0, 100.0f, 3);
			GMicroClimate::SetNumberOfPoints(climate, 1);
			GMicroClimate::SetRecommendedHeight(climate);
			GMicroClimate::SetPos(climate, handPos, 0);
			GMicroClimate::SetStorm(climate, 1.0f);
			GMicroClimate::SetOverCast(climate, 1.0f);
			GMicroClimate::SetPrecipitation(climate, true, false, 1.0f);

			GMicroClimate::LightningStrike(climate, handPos, 0.08f);
			GMicroClimate::CloseDown(climate, &this->stormDuration);

			GMapCoords::LHPointToMapCoords(&mapCoords[0], handPos);
			EffectValues__ApplyGeneralEffectToMapPos(EFFECT_TYPE_BURN,
				mapCoords[0].GetWholeXCoords,
				mapCoords[0].GetWholeZCoords,
				mapCoords[0].GetWholeYCoords, 17.0, 7.0);
			EffectValues__ApplyGeneralEffectToMapPos(EFFECT_TYPE_APPLY_FORCE,
				mapCoords[0].GetWholeXCoords,
				mapCoords[0].GetWholeZCoords,
				mapCoords[0].GetWholeYCoords, 17.0, 7.0);
			EffectValues__ApplyGeneralEffectToMapPos(EFFECT_TYPE_HIT,
				mapCoords[0].GetWholeXCoords,
				mapCoords[0].GetWholeZCoords,
				mapCoords[0].GetWholeYCoords, 17.0, 7.0);

			dustFx[0] = GVisualEffect::RequestPlacedRunning(VISUAL_EFFECT_CREATURE_DUST, handPos, true, 1.10f);
			dustFx[1] = GVisualEffect::RequestPlacedRunning(VISUAL_EFFECT_EARTHQUAKE_DUST, handPos, true, 1.20f);
			dustFx[2] = GVisualEffect::RequestPlacedRunning(VISUAL_EFFECT_PHYSICS_DUST_IMPACT, handPos, true, 1.30f);

			/*VisualEffectCompoundSystem__SetScale(dustFx[0], &this->thunderDustScale);
			VisualEffectCompoundSystem__SetScale(dustFx[1], &this->thunderDustScale);
			VisualEffectCompoundSystem__SetScale(dustFx[2], &this->thunderDustScale);*/

			GCamera__TriggerEarthQuakePWave(7);
			CameraShakeBean bean((float)(clock() / CLOCKS_PER_SEC));
			beanList.push_back(bean);
		}
	}
}

inline void __thiscall Player::FreezeGameTime() {

	if (P_CHEAT_TYPE[PLAYER::CHEAT_INFO::FREEZE_TIME][PLAYER::CHEAT_STATE] == PLAYER::CHEAT_INFO::LOCKED) {

		if (this->isTimeFreezed == false) {
			this->freezedTime = gLandAlignment->g_current_time;
			this->isTimeFreezed = true;
		}
		gLandAlignment->g_current_time = this->freezedTime;
	}
	else if (P_CHEAT_TYPE[PLAYER::CHEAT_INFO::FREEZE_TIME][PLAYER::CHEAT_STATE] == PLAYER::CHEAT_INFO::ENABLED) {
		if (this->isTimeFreezed == true) {
			this->isTimeFreezed = false;
		}
	}
}

inline void __thiscall Player::GetStats(GPlayer* player, int cheatType) {

	float value;
	switch (cheatType) {
	case PLAYER::CHEAT_INFO::ALIGNMENT:
		this->alignment = value = player->GAlignment->getAlignment;
		break;
	case PLAYER::CHEAT_INFO::MANA:
		this->mana = value = player->getMana;
		break;
	case PLAYER::CHEAT_INFO::IMPRESSIVENESS:
		player->getGTown ? this->impressiveness = value = player->getGTown->getImpressiveness : 0;
		break;
	case PLAYER::CHEAT_INFO::TRIBE_TYPE:
		this->tribeType = player->getTribeType;
		break;
	case PLAYER::CHEAT_INFO::STATS_TOWN_POPULATION:
		this->townPopulation = value = player->getTotalPopulation;
		break;
	case PLAYER::CHEAT_INFO::STATS_TOWN_TECHLEVEL:
		player->getGTown ? this->townTechLevel = value = player->getGTown->getGTownCenter->getTechLevel : 0;
		break;
	case PLAYER::CHEAT_INFO::STATS_ARMY_POPULATION:
		this->totalPlatoon = value = player->totalSoldiers;
		break;
	}
	P_CURRENT_STATE_TYPE[cheatType][PLAYER::CHEAT_INFO::AMOUNT] = value;
}

inline void __thiscall Player::SetStats(GPlayer* player, int cheatType) {

	switch (cheatType) {
	case PLAYER::CHEAT_INFO::ALIGNMENT:
		this->SetAlignment(player);
		break;
	case PLAYER::CHEAT_INFO::MANA:
		this->SetMana(player);
		break;
	case PLAYER::CHEAT_INFO::TRIBE_TYPE:
		this->SetTribeType(player);
		break;
	case PLAYER::CHEAT_INFO::TRIBUTE:
		this->SetTribute(player);
		break;
	case PLAYER::CHEAT_INFO::CREATURE_TYPE:
		this->SwapCreature(player);
		break;
	case PLAYER::CHEAT_INFO::COLOUR:
		this->SetColour();
		break;
	case PLAYER::CHEAT_INFO::IMPRESSIVENESS:
		this->SetImpressiveness(player);
		break;
	case PLAYER::CHEAT_INFO::CONST_BIRTH:
		this->SubstateTriggerGlobalBirth();
		break;
	case PLAYER::CHEAT_INFO::GLOBAL_INFLUENCE:
		this->SetGlobalInfluence();
		break;
	case PLAYER::CHEAT_INFO::SHAPED_ROADS:
		myModPtr->StreetFormatInit((bool)P_CHEAT_TYPE[cheatType][PLAYER::CHEAT_INFO::AMOUNT]);
		break;
	case PLAYER::CHEAT_INFO::FEMALE_SOLDIER:
		this->SwitchSoldierGender();
		break;
	case PLAYER::CHEAT_INFO::NO_WONDER_CHARGE:
		this->RemoveWonderCharge();
		break;
	case PLAYER::CHEAT_INFO::INF_MINE:
		this->SetInfiniteResource();
		break;
	case PLAYER::CHEAT_INFO::INF_RESOURCE_PILE:
		this->SetInfiniteResource();
		break;
	case PLAYER::CHEAT_INFO::NO_FLAG:
		this->HideBanners();
		break;
	case PLAYER::CHEAT_INFO::CREATE_ARMY_THING:
		this->CreateArmyThing(player);
		break;
	case PLAYER::CHEAT_INFO::SET_GLOBAL_ARMY_LEVEL:
		this->SetInitialLevelOfPlayerArmyThing();
		break;
	case PLAYER::CHEAT_INFO::START_PLAYGROUND_GAME:
		myModPtr->StartPlaygroundGame((CHAR*)P_LAND_NAME);
		break;
	case PLAYER::CHEAT_INFO::THOR_POWER:
		this->SetThorPower(player);
		break;
	case PLAYER::CHEAT_INFO::WINDOWED_MODE:
		myModPtr->SetWindowedMode();
		break;
	case PLAYER::CHEAT_INFO::FREEZE_TIME:
		this->FreezeGameTime();
		break;
	default:
		break;
	}
}

inline void __thiscall Player::Process() {

	GPlayer* player = myPlayer.GetPlayer();
	if (player) {
		for (int cheatType = PLAYER::CHEAT_INFO::FIRST; cheatType < PLAYER::CHEAT_INFO::CHEAT_LAST; cheatType++) {
			if (P_CHEAT_TYPE[cheatType][PLAYER::CHEAT_INFO::CHEAT_STATE] == PLAYER::CHEAT_INFO::ENABLED) {
				this->SetStats(player, cheatType);
				P_CHEAT_TYPE[cheatType][PLAYER::CHEAT_INFO::CHEAT_STATE] = PLAYER::CHEAT_INFO::DISABLED;
			}
			else if (P_CHEAT_TYPE[cheatType][PLAYER::CHEAT_INFO::CHEAT_STATE] == PLAYER::CHEAT_INFO::LOCKED) {
				this->SetStats(player, cheatType);
			}
			this->GetStats(player, cheatType);
		}
	}
}
