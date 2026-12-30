#include "pch.h"

Creature myCreature;
Creature* myCreaturePtr = &myCreature;

void __thiscall Creature::ForceAction(GCreature* creature, GCreaturePhysical* cPhysical, int cheatType) {

	if (GCreaturePhysical::GetHealth(cPhysical) >= 0.2) {
		if (creature) {
			GCreatureMental* cMental = creature->GCreatureMental;
			GCreatureBelief* cBelief = CreatureMental__GetBeliefAboutObject(creature, creature);

			GCreature::FinishActionUnsuccessfullyEx(creature, "Doing custom shits!", true, true);

			for (int i = 0; i < (int)C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::DURATION]; i++) {
				GCreature::ForceActivityAndForceAction(creature, 17, 0,
					(int)C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT],
					cBelief,
					0,
					1,
					1,
					1);
			}
		}
	}
}

void __thiscall Creature::ForceAnimation(GCreature* creature, GCreaturePhysical* cPhysical, int cheatType) {

	if (GCreaturePhysical::GetHealth(cPhysical) >= 0.2) {

		GCreatureMental* cMental = creature->GCreatureMental;
		GameEntity beliefOverobj = CreatureMental__AddBeliefAboutObject(cMental, creature, creature);
		GCreatureSubActionAgenda* subActionAgenda = &cMental->GCreaturePlan->GCreatureSubActionAgenda;

		GCreature::FinishActionUnsuccessfullyEx(creature, "Doing custom shits!", true, true);
		GCreature::ForceActivityAndForceAction(creature, 17, 0, 21, (GameEntity*)beliefOverobj, 0, 1, 1, 1);
		CreatureSubActionAgenda__ClearSubActionAgenda(subActionAgenda);

		for (int i = 0; i < (int)C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::DURATION]; i++) {
			int Operator = Base__operatornew(32);

			GameEntity actionArgs = CreatureSubActionArgumentBundle__CreatureSubActionArgumentBundle(Operator, "%i", (int)C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT]);
			CreatureSubActionAgenda__AddSubAction(
				subActionAgenda,
				10,
				(GameEntity*)actionArgs,
				0,
				0,
				0,
				-1);
		}
	}
}

inline void __thiscall Creature::SetStats(GCreature* creature, GCreaturePhysical* cPhysical, GLH3DCreature* c3D,
	GCreatureEmotional* cEmotion, int cheatType) {
	switch (cheatType) {
	case CREATURE::CHEAT_INFO::ALIGNMENT:
		goto LABEL_DEFAULT;
	case CREATURE::CHEAT_INFO::FATNESS:
		goto LABEL_DEFAULT;
	case CREATURE::CHEAT_INFO::MUSCLE:
		goto LABEL_DEFAULT;
	case CREATURE::CHEAT_INFO::SIZE:
	LABEL_DEFAULT:
		GCreature::SetCurrentScriptTransitionalAttributeValue(creature, cheatType, (float)C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT]);
		break;
	case CREATURE::CHEAT_INFO::HAIR_LENGTH:
		GLH3DCreature::SetHairLength(c3D, (float)C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT], false);
		break;
	case CREATURE::CHEAT_INFO::AGE:
		cPhysical->GCreatureStats->getAge = (float)C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT] * 100;
		break;
	case CREATURE::CHEAT_INFO::HEALTH:
		GCreaturePhysical::SetHealth(cPhysical, (float)C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT]);
		break;
	case CREATURE::CHEAT_INFO::ENERGY:
		GCreaturePhysical::SetEnergy(cPhysical, (float)C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT]);
		break;
	case CREATURE::CHEAT_INFO::FEAR:
		cEmotion->getFear = (float)C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT];
		break;
	case CREATURE::CHEAT_INFO::ANGER:
		cEmotion->getAnger = (float)C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT];
		break;
	case CREATURE::CHEAT_INFO::BOREDOM:
		cEmotion->getBoredom = (float)C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT];
		break;
	}
}

inline void __thiscall Creature::GetStats(GCreature* creature, GCreaturePhysical* cPhysical, GLH3DCreature* c3D,
	GCreatureEmotional* cEmotion, int cheatType) {
	float value;
	switch (cheatType) {
	case CREATURE::CHEAT_INFO::ALIGNMENT:
		this->alignment = value = creature->GAlignment->getAlignment;
		break;
	case CREATURE::CHEAT_INFO::FATNESS:
		this->fatness = value = cPhysical->GCreatureStats->getFatness;
		break;
	case CREATURE::CHEAT_INFO::MUSCLE:
		this->muscle = value = cPhysical->GCreatureStats->getMuscle;
		break;
	case CREATURE::CHEAT_INFO::SIZE:
		this->size = value = cPhysical->GCreatureStats->getSize;
		break;
	case CREATURE::CHEAT_INFO::HAIR_LENGTH:
		this->hairLength = value = GLH3DCreature::GetHairLength(c3D);
		break;
	case CREATURE::CHEAT_INFO::AGE:
		this->age = value = cPhysical->GCreatureStats->getAge;
		break;
	case CREATURE::CHEAT_INFO::HEALTH:
		this->health = value = GCreaturePhysical::GetHealth(cPhysical);
		break;
	case CREATURE::CHEAT_INFO::ENERGY:
		this->energy = value = cPhysical->GCreatureStats->getEnergy;
		break;
	case CREATURE::CHEAT_INFO::FEAR:
		this->fear = value = cEmotion->getFear;
		break;
	case CREATURE::CHEAT_INFO::ANGER:
		this->anger = value = cEmotion->getAnger;
		break;
	case CREATURE::CHEAT_INFO::BOREDOM:
		this->boredom = value = cEmotion->getBoredom;
		break;
	}
	C_CURRENT_STATE_TYPE[cheatType][CREATURE::CHEAT_INFO::AMOUNT] = value;
}

void __thiscall Creature::Process() {

	GPlayer* player = myPlayer.GetPlayer();
	if (player) {

		GCreature* creature = player->getGCreature;
		if (creature) {

			GCreaturePhysical* cPhysical = creature->GCreaturePhysical;
			GLH3DCreature* c3D = creature->GCreaturePhysical->GLH3DCreature;
			GCreatureEmotional* cEmotion = creature->GCreatureEmotional;

			for (int cheatType = CREATURE::CHEAT_INFO::FIRST; cheatType < CREATURE::CHEAT_INFO::CHEAT_LAST; cheatType++) {

				if (C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::CHEAT_STATE] == CREATURE::CHEAT_INFO::ENABLED) {

					if (cheatType == CREATURE::CHEAT_INFO::CUSTOM_ANIMATION)
						this->ForceAnimation(creature, cPhysical, cheatType);
					else if (cheatType == CREATURE::CHEAT_INFO::CUSTOM_ACTION)
						this->ForceAction(creature, cPhysical, cheatType);
					else
						this->SetStats(creature, cPhysical, c3D, cEmotion, cheatType);
					C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::CHEAT_STATE] = CREATURE::CHEAT_INFO::DISABLED;
				}
				else if (C_CHEAT_TYPE[cheatType][CREATURE::CHEAT_INFO::CHEAT_STATE] == CREATURE::CHEAT_INFO::LOCKED) {

					this->SetStats(creature, cPhysical, c3D, cEmotion, cheatType);
				}
				this->GetStats(creature, cPhysical, c3D, cEmotion, cheatType);
			}
		}
	}
}
