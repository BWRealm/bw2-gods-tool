#include "pch.h"

Entity myEntity;
Entity* myEntityPtr = &myEntity;

void __thiscall Entity::CreateVisualEffectWithScaleAndDuration(GPlayer* player) {

	GVisualEffect* vEffect = GVisualEffect::RequestPlacedRunning(G_GAME_THING[GAME_THING::INFO::TYPE][GAME_THING::INFO::TYPE_NAME],
		&player->GetRenderHand()->getGLHPoint,
		1,
		G_GAME_THING[GAME_THING::INFO::TYPE][GAME_THING::INFO::DURATION]);
}

void __thiscall Entity::DestroyAbodeUnderHand(GPlayer* player) {

	GInterfaceCollisionData* cData = player->GetRealInterface(player, 0)->getGHandMachine->getGInterfaceCollisionData;
	if (cData) {
		GObject* object = GInterfaceCollisionData::GetObjectA(cData);
		if (object) {
			if (GObject::GetType(object) == 0 && !GGameThingWithPos::IsInScript(object)) {
				GAbode::MarkForUnbuild(object, true, true);
			}
		}
	}
}

void __thiscall Entity::RotateAbodeUnderHand() {

	GInterfaceCollisionData* cData = this->GetRealInterface()->getGHandMachine->getGInterfaceCollisionData;
	if (cData) {
		GObject* object = GInterfaceCollisionData::GetObjectA(cData);
		if (object) {
			GObject3D* object3D = GObject::GetObject3D(object);
			if (object3D) {

				GObject3D::SetPosYScale(object3D, &object3D->getLHPoint, this->entityRotation, 1.0f);
				GObject3D::SetPosition(object3D, &object3D->getLHPoint);

				this->entityRotation += 0.025;
				if (this->entityRotation > 360) {
					this->entityRotation = 0.0f;
				}
			}
		}
	}
}

void __thiscall Entity::CreateGameThing(GPlayer* player) {

	GInterface* iface = this->GetRealInterface();
	if (iface) {
		DWORD_PTR gameThing;
		GMapCoords mapCoords;
		GTown* town;
		GAbode* abode;
		int entityType = G_GAME_THING[GAME_THING::INFO::TYPE][GAME_THING::INFO::TYPE_NAME];
		int entityGenus = G_GAME_THING[GAME_THING::INFO::TYPE][GAME_THING::INFO::GENUS_NAME];
		int playerId = G_GAME_THING[GAME_THING::INFO::TYPE][GAME_THING::INFO::OWNER_ID];

		gameThing = GScript::CreateScriptThing(&iface->getGHandMachine->getGLHPoint, entityType, entityGenus, 0.0f, 0);
		GMapCoords::LHPointToMapCoords(&mapCoords, &iface->getGHandMachine->getGLHPoint);

		switch (entityType) {
		case SCRIPT_OBJECT_TYPE_ABODE:
			abode = (GAbode*)gameThing;
			town = GGame::GetPlayer(GGameInstance, playerId)->getGTown;
			if (town) {
				GTown::RemoveStructureFromTown(town, abode);
				GTown::AddStructureToTown(town, abode);
				GGame::ForceNeedUpdateInfluence(GGameInstance);
			}
			break;
		case SCRIPT_OBJECT_TYPE_VILLAGER:
		case SCRIPT_OBJECT_TYPE_VILLAGER_CHILD:
			town = GGame::GetPlayer(GGameInstance, playerId)->getGTown;
			if (town) {
				GTown::AddVillagerToTown(town, (GVillager*)gameThing);
			}
			GVillager::ResetStateStack((GVillager*)gameThing, true);
			GStateDriven::SetTopState((GVillager*)gameThing, VILLAGER_SUBSTATE_HEALING, 10);
			GVillager::DecideWhatToDo((GVillager*)gameThing);
			break;
		default:
			break;
		}
		GVisualEffect::RequestPlacedRunning(VISUAL_EFFECT_MANA_EXHAUST, &iface->getGHandMachine->getGLHPoint, true, 1.30f);
	}
}

inline void __thiscall Entity::SetState(GPlayer* player, int cheatType) {

	switch (cheatType) {
	case GAME_THING::ENTITY::CREATE_SCRIPT_OBJECT:
		this->CreateGameThing(player);
		break;
	case GAME_THING::ENTITY::ABODE_PROPERTY:
		break;
	case GAME_THING::ENTITY::VISUAL_EFFECT:
		this->CreateVisualEffectWithScaleAndDuration(player);
		break;
	case GAME_THING::ENTITY::DESTROY_ABODE:
		this->DestroyAbodeUnderHand(player);
		break;
	case GAME_THING::ENTITY::ROTATION:
		this->RotateAbodeUnderHand();
		break;
	default:
		break;
	}
}

inline void __thiscall Entity::Process() {

	GPlayer* player = this->GetPlayer();
	if (player) {
		for (int cheatType = GAME_THING::ENTITY::ENTITY_FIRST; cheatType < GAME_THING::ENTITY::ENTITY_LAST; cheatType++) {
			if (G_GAME_THING[cheatType][GAME_THING::INFO::CURRENT_STATE] == GAME_THING::INFO::ENABLED) {
				this->SetState(player, cheatType);
				G_GAME_THING[cheatType][GAME_THING::INFO::CURRENT_STATE] = GAME_THING::INFO::DISABLED;
			}
			else if (G_GAME_THING[cheatType][GAME_THING::INFO::CURRENT_STATE] == GAME_THING::INFO::LOCKED) {
				this->SetState(player, cheatType);
			}
		}
	}
}
