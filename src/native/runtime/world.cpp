#include "bridge.h"

namespace bw2 {
static void spawn(GGame* game, GHandMachine* hand, const Command& command) {
	const auto type = command.value;
	auto* owner = GGame::GetPlayer(game, command.owner);
	if (!owner) return;
	auto* town = owner->getGTown;
	if (type != 12 && !town) return;
	const auto result = GScript::CreateScriptThing(&hand->getGLHPoint, type, command.option, 0.0f, 0);
	if (!result) return;
	if (type == SCRIPT_OBJECT_TYPE_ABODE) {
		auto* abode = reinterpret_cast<GAbode*>(result);
		GTown::RemoveStructureFromTown(town, abode);
		GTown::AddStructureToTown(town, abode);
		GGame::ForceNeedUpdateInfluence(game);
	} else if (type == SCRIPT_OBJECT_TYPE_VILLAGER || type == SCRIPT_OBJECT_TYPE_VILLAGER_CHILD) {
		auto* villager = reinterpret_cast<GVillager*>(result);
		GTown::AddVillagerToTown(town, villager);
		GVillager::ResetStateStack(villager, true);
		GStateDriven::SetTopState(villager, VILLAGER_SUBSTATE_HEALING, 10);
		GVillager::DecideWhatToDo(villager);
	}
	GVisualEffect::RequestPlacedRunning(VISUAL_EFFECT_MANA_EXHAUST, &hand->getGLHPoint, 1, 1.30f);
}

static void army(GGame* game, GPlayer* player, GInterface* iface, const Command& command) {
	auto* town = player->getGTown;
	auto* owner = GGame::GetPlayer(game, command.owner);
	if (!town || !owner) return;
	GMapCoords coords = town->GMapCoords;
	if (command.location == 0) {
		if (auto* selected = GInterface::GetTownUnderHand(iface)) {
			coords = selected->GMapCoords;
			auto* point = GUtils__GetRandomPosAroundCircle(&coords, &coords, 25.0f);
			if (!point) return;
			coords = *point;
		}
	} else {
		auto* point = GHandMachine::GetPosition(iface->getGHandMachine);
		if (!point) return;
		GMapCoords::LHPointToMapCoords(&coords, point);
	}
	if (command.value <= PLATOON_INFO_MONKS) {
		auto* unit =
		    GArmyUtils::CreateUsefulPlatoon(&coords, command.value, TRIBE_TYPE_FIRST, command.option, town);
		if (unit) GPlatoon::SetPlayer(unit, owner);
	} else {
		GArmyUtils::CreateSiegeWeapon(&coords, TRIBE_TYPE_FIRST, owner, town);
	}
}

void applyWorld(GGame* game, GPlayer* player, Frame& frame) {
	const auto& effect = frame[F::Effect];
	if (effect.active()) {
		if (auto* hand = GPlayer::GetRenderHand())
			GVisualEffect::RequestPlacedRunning(effect.value, &hand->getGLHPoint, effect.option,
			                                    static_cast<float>(effect.owner));
	}
	if (!frame[F::Spawn].active() && !frame[F::Army].active() && !frame[F::Rotate].active() &&
	    !frame[F::Demolish].active())
		return;
	auto* iface = GPlayer::GetRealInterface(player, 0);
	if (!iface || !iface->getGHandMachine) return;
	auto* hand = iface->getGHandMachine;
	if (frame[F::Army].active()) army(game, player, iface, frame[F::Army]);
	if (frame[F::Spawn].active()) spawn(game, hand, frame[F::Spawn]);
	if (!frame[F::Rotate].active() && !frame[F::Demolish].active()) return;
	auto* collision = hand->getGInterfaceCollisionData;
	auto* object = collision ? GInterfaceCollisionData::GetObjectA(collision) : nullptr;
	if (!object || GObject::GetType(object) != 0 || GGameThingWithPos::IsInScript(object)) return;
	if (frame[F::Demolish].active()) {
		GAbode::MarkForUnbuild(object, true, true);
	} else if (auto* model = GObject::GetObject3D(object)) {
		static float rotation = 0;
		GObject3D::SetPosYScale(model, &model->getLHPoint, rotation, 1.0f);
		GObject3D::SetPosition(model, &model->getLHPoint);
		rotation = std::fmod(rotation + 0.025f, 360.0f);
	}
}
} // namespace bw2
