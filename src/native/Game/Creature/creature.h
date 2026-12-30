#pragma once

#include "pch.h"

class Creature
{
public:
	void __thiscall Process();
	float alignment, fatness, muscle, size, hairLength, age, health, energy, fear, anger, boredom;
protected:
private:
	inline void __thiscall SetStats(GCreature* creature, GCreaturePhysical* cPhysical, GLH3DCreature* c3D,
		GCreatureEmotional* cEmotion, int cheatType);
	inline void __thiscall GetStats(GCreature* creature, GCreaturePhysical* cPhysical, GLH3DCreature* c3D,
		GCreatureEmotional* cEmotion, int cheatType);
	void __thiscall ForceAnimation(GCreature* creature, GCreaturePhysical* cPhysical, int cheatType);
	void __thiscall ForceAction(GCreature* creature, GCreaturePhysical* cPhysical, int cheatType);
};
extern Creature myCreature;
extern Creature* myCreaturePtr;

namespace CREATURE {

	enum CHEAT_INFO {

		FIRST,
		ENABLED,
		LOCKED,
		NO_STATE,
		ALIGNMENT = 0,
		FATNESS,
		MUSCLE,
		SIZE,
		HAIR_LENGTH,
		AGE,
		HEALTH,
		ENERGY,
		FEAR,
		ANGER,
		BOREDOM,
		CUSTOM_ANIMATION,
		CUSTOM_ACTION,
		CHEAT_LAST,

		CHEAT_STATE = 0,
		DISABLED = 0,
		AMOUNT = 1,
		DURATION = 2,
	};
}
