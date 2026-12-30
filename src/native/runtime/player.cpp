#include "bridge.h"

namespace bw2 {
namespace {
Shake shake;
bool frozen = false;
float frozenTime = 0;
void setTribe(GPlayer* player, int tribe) {

	GPlayer::SetTribeType(player, tribe);
	for (GTown* town = player->getGTown; town; town = town->getNextTown) {
		if (town) {
			for (GWorkShop* workShop = town->GWorkshop; workShop; workShop = workShop->getNext) {
				if (workShop) GWorkShop::RecreateFlags(workShop);
			}
			if (town->getNumberOfArmouries) {
				for (GArmoury* armoury = town->GArmoury; armoury; armoury = armoury->getNext) {
					if (armoury) GArmoury::RecreateFlags(armoury);
				}
			}
			// GTown::RecreateAllArmouryFlags(town);
		}
	}
}
void setColour(GGame* game, int index) {
	auto* playerColourArr = reinterpret_cast<DWORD*>(0x00D9B4D4);

	unsigned int colour = playerColourArr[index];
	if (index == 0) {
		playerColourArr[1] = 4294919750;
		playerColourArr[0] = colour = 4282908500;
	} else if (index == 1) {
		playerColourArr[1] = 4282908500;
		playerColourArr[0] = colour = 4294919750;
	} else {
		playerColourArr[1] = 4294919750;
		playerColourArr[0] = colour;
	}
	for (int playerId = 0; playerId < 7; playerId++) {
		GPlayer* player = GGame::GetPlayer(game, playerId);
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
void swapCreature(GGame* game, GPlayer* player, int type) {
	auto* iface = GPlayer::GetRealInterface(player, 0);
	if (!iface || !iface->getGHandMachine) return;
	auto* point = GHandMachine::GetPosition(iface->getGHandMachine);
	if (!point) return;
	GMapCoords coords{};
	GMapCoords::LHPointToMapCoords(&coords, point);
	if (auto* old = player->getGCreature) {
		auto* mental = old->GCreatureMental;
		if (!mental || !mental->GCreaturePlan || !old->GCreaturePhysical) return;
		for (int i = 0; i < 3; ++i) {
			if (auto* toy = GCreature::GetToy(old, i)) MobileStatic__ToBeDeleted(toy);
		}
		GPlayer::SetCreature(player, 0);
		GCreature::StopWhatIAmDoing(old, 1, 1);
		GCreaturePlan::Clear(mental->GCreaturePlan);
		GCreature::SetPlayer(old, 0);
		GCreatureDesires::SetToZero(&mental->GCreatureDesires);
		GCreature::SetFizz(old, 1.0, 2.0, 1);
		GCreature::ToBeDeleted(old);
	}
	if (type < CREATURE_TYPE_LAST) {
		auto* info = reinterpret_cast<void*>(1164 * type + 24762568);
		if (GCreature::Create(&coords, info, player, player)) GGame::SaveMyCreature(game);
	}
}

void substateTriggerGlobalBirth(bool enabled) {

	if (enabled)
		assm::Patch_(0x0068E763, "\x66\x83\xBE\x26\x06\x00\x00\x01", 8);
	else
		assm::Patch_(0x0068E763, "\x66\x83\xBE\x26\x06\x00\x00\x00", 8);
}
void switchSoldierGender(bool enabled) {

	if (enabled)
		assm::Patch_(0x0068EE43, "\x83\xF8\x00", 3);
	else
		assm::Patch_(0x0068EE43, "\x83\xF8\x01", 3);
}
void removeWonderCharge(bool enabled) {

	if (enabled)
		assm::Patch_(0x0081CE26, "\x0F\x2F\x86\x38\x02\x00\x00", 7);
	else
		assm::Patch_(0x0081CE26, "\x0F\x2F\x86\x34\x02\x00\x00", 7);
}
void setInfiniteResource(bool enabled) {

	if (enabled) {
		assm::Patch_(0x005C0D79, "\x90\x90", 2);
	} else {
		assm::Patch_(0x005C0D79, "\x2B\xC7", 2);
	}
}
void haltMineDepletion(bool enabled) {

	if (enabled)
		assm::Patch_(0X008252CA, "\x90\x90\x90\x90", 4);
	else
		assm::Patch_(0X008252CA, "\xF3\x0F\x5C\xC2", 4);
}
void hideBanners(bool enabled) {

	DWORD FlagBase__DrawFlagsInWideScreen = 0x00D71498;
	if (enabled)
		*(bool*)FlagBase__DrawFlagsInWideScreen = false;
	else
		*(bool*)FlagBase__DrawFlagsInWideScreen = true;
}
void lightning(GPlayer* player) {
	static float duration = 1.0f;

	SHORT lCtrl = GetAsyncKeyState(VK_LSHIFT);
	SHORT lClick = GetAsyncKeyState(VK_LBUTTON);

	if ((lCtrl & 0x8000) && (lClick & 0x8000)) {

		GMapCoords mapCoords[2];

		GInterface* iface = GPlayer::GetRealInterface(player, 0);
		if (iface && iface->getGHandMachine) {
			GLHPoint* handPos = &iface->getGHandMachine->getGLHPoint;

			GMicroClimate* climate = GMicroClimate::Create(handPos, handPos, 0, 100.0f, 3);
			if (!climate) return;
			GMicroClimate::SetNumberOfPoints(climate, 1);
			GMicroClimate::SetRecommendedHeight(climate);
			GMicroClimate::SetPos(climate, handPos, 0);
			GMicroClimate::SetStorm(climate, 1.0f);
			GMicroClimate::SetOverCast(climate, 1.0f);
			GMicroClimate::SetPrecipitation(climate, true, false, 1.0f);

			GMicroClimate::LightningStrike(climate, handPos, 0.08f);
			GMicroClimate::CloseDown(climate, &duration);

			GMapCoords::LHPointToMapCoords(&mapCoords[0], handPos);
			EffectValues__ApplyGeneralEffectToMapPos(EFFECT_TYPE_BURN, mapCoords[0].GetWholeXCoords,
			                                         mapCoords[0].GetWholeZCoords,
			                                         mapCoords[0].GetWholeYCoords, 17.0, 7.0);
			EffectValues__ApplyGeneralEffectToMapPos(EFFECT_TYPE_APPLY_FORCE, mapCoords[0].GetWholeXCoords,
			                                         mapCoords[0].GetWholeZCoords,
			                                         mapCoords[0].GetWholeYCoords, 17.0, 7.0);
			EffectValues__ApplyGeneralEffectToMapPos(EFFECT_TYPE_HIT, mapCoords[0].GetWholeXCoords,
			                                         mapCoords[0].GetWholeZCoords,
			                                         mapCoords[0].GetWholeYCoords, 17.0, 7.0);

			GVisualEffect::RequestPlacedRunning(VISUAL_EFFECT_CREATURE_DUST, handPos, true, 1.10f);
			GVisualEffect::RequestPlacedRunning(VISUAL_EFFECT_EARTHQUAKE_DUST, handPos, true, 1.20f);
			GVisualEffect::RequestPlacedRunning(VISUAL_EFFECT_PHYSICS_DUST_IMPACT, handPos, true, 1.30f);

			GCamera__TriggerEarthQuakePWave(7);
			shake.start(GetTickCount64());
		}
	}
}

void settings(Frame& frame, bool stop) {
	struct Toggle {
		F id;
		void (*apply)(bool);
	};
	const Toggle toggles[] = {{F::Birth, substateTriggerGlobalBirth},
	                          {F::Roads, setRoads},
	                          {F::FemaleSoldiers, switchSoldierGender},
	                          {F::FreeWonders, removeWonderCharge},
	                          {F::Resources, setInfiniteResource},
	                          {F::Mines, haltMineDepletion},
	                          {F::HideBanners, hideBanners}};
	static std::array<bool, featureCount> enabled{};
	for (const auto& toggle : toggles) {
		bool& previous = enabled[indexOf(toggle.id)];
		const bool next = !stop && frame[toggle.id].active();
		if (previous != next) {
			toggle.apply(next);
			previous = next;
		}
	}
}
} // namespace

void resetPlayer(Frame& frame) {
	settings(frame, true);
	if (shake.deadline) {
		shake = {};
		GCamera__TriggerEarthQuakePWave(0);
	}
	frozen = false;
}

void applyPlayer(GGame* game, GPlayer* player, Frame& frame) {
	settings(frame, false);
	if (shake.expired(GetTickCount64())) GCamera__TriggerEarthQuakePWave(0);
	auto* town = player->getGTown;
	if (auto* alignment = player->GAlignment) {
		const Command& command = frame[F::PlayerAlignment];
		if (command.active()) {
			GAlignment__CrudeSet(alignment, command.value / 100.0f);
			if (command.mode == Mode::Once) GPlayer::AlignmentSwoopAllOwnedTowns(player);
		}
		frame.stats[indexOf(F::PlayerAlignment)] = readNumber(alignment->getAlignment, 100);
	}
	if (frame[F::Mana].active()) GPlayer::SetMana(player, static_cast<float>(frame[F::Mana].value));
	if (frame[F::Impressiveness].active() && town)
		town->getImpressiveness = static_cast<float>(frame[F::Impressiveness].value);
	frame.stats[indexOf(F::Mana)] = readNumber(player->getMana);
	frame.stats[indexOf(F::Impressiveness)] = town ? readNumber(town->getImpressiveness) : 0;
	frame.stats[indexOf(F::TownPopulation)] = readNumber(player->getTotalPopulation);
	frame.stats[indexOf(F::Soldiers)] = readNumber(player->totalSoldiers);
	frame.stats[indexOf(F::Technology)] =
	    town && town->getGTownCenter ? readNumber(town->getGTownCenter->getTechLevel) : 0;
	if (frame[F::Tribe].active()) setTribe(player, frame[F::Tribe].value);
	if (frame[F::Colour].active()) setColour(game, frame[F::Colour].value);
	if (frame[F::Tribute].active()) {
		int amount = frame[F::Tribute].value;
		int currency = GPlayer::AdjustCurrency(amount, amount);
		if (amount >= 0)
			GPlayer::AddToCurrency(player, currency, currency);
		else
			GPlayer::RemoveFromCurrency(player, currency, currency);
	}
	if (frame[F::Influence].mode != Mode::Empty) GGame::SetDebugGathering(game, frame[F::Influence].active());
	if (frame[F::MeleeLevel].active())
		game->setGlobalMeleeLevel = ARMY_UNIT_TYPE_MELEE_1 + frame[F::MeleeLevel].value;
	if (frame[F::RangedLevel].active())
		game->setGlobalRangedLevel = ARMY_UNIT_TYPE_RANGED_1 + frame[F::RangedLevel].value;
	if (frame[F::SiegeLevel].active()) game->setGlobalSiegeLevel = frame[F::SiegeLevel].value;
	if (frame[F::Lightning].active()) lightning(player);
	if (frame[F::Freeze].active()) {
		if (!frozen) frozenTime = *GLandAlignment::currentTime;
		*GLandAlignment::currentTime = frozenTime;
	}
	frozen = frame[F::Freeze].active();
	if (frame[F::Windowed].active()) {
		auto* screen = reinterpret_cast<GLHScreen*>(GLHScreen::RunInMSWindow_int__currently_changing_mode);
		GLHScreen::RunInMSWindow(screen, frame[F::Windowed].value != 0);
	}
	if (frame[F::CreatureType].active()) swapCreature(game, player, frame[F::CreatureType].value);
}
} // namespace bw2
