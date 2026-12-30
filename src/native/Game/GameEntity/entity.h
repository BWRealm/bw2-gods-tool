#pragma once

#include "pch.h"

#include "Game/Player/player.h"
class Entity :
	public Player
{
public:
	virtual void __thiscall Process();
protected:
private:
	void __thiscall SetState(GPlayer* player, int cheatType);
	void __thiscall CreateGameThing(GPlayer* player);
	void __thiscall CreateVisualEffectWithScaleAndDuration(GPlayer* player);
	void __thiscall RotateAbodeUnderHand();
	void __thiscall DestroyAbodeUnderHand(GPlayer* player);
private:
	float entityRotation = 0.0f;
};
extern Entity myEntity;
extern Entity* myEntityPtr;

namespace GAME_THING {

	enum INFO {
		STATE_FIRST,
		ENABLED,
		DISABLED,
		LOCKED,
		AMOUNT,
		TYPE,
		DURATION,
		ANGLE,
		SCALE,
		OWNER_ID,
		TYPE_NAME,
		GENUS_NAME,
		STATE_LAST,
		CURRENT_STATE = 0,
	};

	enum ENTITY {
		ENTITY_FIRST,
		CREATE_SCRIPT_OBJECT,
		VISUAL_EFFECT,
		ABODE_PROPERTY,
		DESTROY_ABODE,
		ROTATION,
		DELETION,
		ENTITY_LAST,
	};
}
