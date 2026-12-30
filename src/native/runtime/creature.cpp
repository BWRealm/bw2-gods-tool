#include "bridge.h"

namespace bw2 {
static void perform(GCreature* creature, const Command& command) {
	auto* mental = creature->GCreatureMental;
	if (!mental || !mental->GCreaturePlan || GCreaturePhysical::GetHealth(creature->GCreaturePhysical) < 0.2f)
		return;
	if (command.id == F::Action) {
		auto* belief = CreatureMental__GetBeliefAboutObject(mental, creature);
		if (!belief) return;
		GCreature::FinishActionUnsuccessfullyEx(creature, "Editor action", true, true);
		for (int i = 0; i < command.option; ++i)
			GCreature::ForceActivityAndForceAction(creature, 17, 0, command.value, belief, 0, 1, 1, 1);
	} else {
		auto belief = CreatureMental__AddBeliefAboutObject(mental, creature, creature);
		if (!belief) return;
		auto* agenda = &mental->GCreaturePlan->GCreatureSubActionAgenda;
		GCreature::FinishActionUnsuccessfullyEx(creature, "Editor animation", true, true);
		GCreature::ForceActivityAndForceAction(creature, 17, 0, 21, reinterpret_cast<DWORD*>(belief), 0, 1, 1,
		                                       1);
		CreatureSubActionAgenda__ClearSubActionAgenda(agenda);
		for (int i = 0; i < command.option; ++i) {
			int memory = Base__operatornew(32);
			if (!memory) return;
			auto args =
			    CreatureSubActionArgumentBundle__CreatureSubActionArgumentBundle(memory, "%i", command.value);
			if (!args) return;
			CreatureSubActionAgenda__AddSubAction(agenda, 10, reinterpret_cast<DWORD*>(args), 0, 0, 0, -1);
		}
	}
}

void applyCreature(GCreature* creature, Frame& frame) {
	if (!creature || !creature->GCreaturePhysical) return;
	auto* physical = creature->GCreaturePhysical;
	auto* stats = physical->GCreatureStats;
	auto* emotions = creature->GCreatureEmotional;
	auto* model = physical->GLH3DCreature;
	if (!stats) return;
	auto scaled = [&](F id) { return static_cast<float>(frame[id].value) / 100.0f; };
	auto report = [&](F id, float value) { frame.stats[indexOf(id)] = readNumber(value, 100); };
	for (auto id : {F::CreatureAlignment, F::Fatness, F::Muscle, F::Size}) {
		if (frame[id].active() && creature->GAlignment && model)
			GCreature::SetCurrentScriptTransitionalAttributeValue(
			    creature, static_cast<int>(id) - static_cast<int>(F::CreatureAlignment), scaled(id));
	}
	if (creature->GAlignment) report(F::CreatureAlignment, creature->GAlignment->getAlignment);
	report(F::Fatness, stats->getFatness);
	report(F::Muscle, stats->getMuscle);
	report(F::Size, stats->getSize);
	if (model) {
		if (frame[F::Hair].active()) GLH3DCreature::SetHairLength(model, scaled(F::Hair), false);
		report(F::Hair, GLH3DCreature::GetHairLength(model));
	}
	if (frame[F::Age].active()) stats->getAge = static_cast<float>(frame[F::Age].value);
	frame.stats[indexOf(F::Age)] = readNumber(stats->getAge);
	if (frame[F::Health].active()) GCreaturePhysical::SetHealth(physical, scaled(F::Health));
	if (frame[F::Energy].active()) GCreaturePhysical::SetEnergy(physical, scaled(F::Energy));
	report(F::Health, GCreaturePhysical::GetHealth(physical));
	report(F::Energy, stats->getEnergy);
	if (emotions) {
		if (frame[F::Fear].active()) emotions->getFear = scaled(F::Fear);
		if (frame[F::Anger].active()) emotions->getAnger = scaled(F::Anger);
		if (frame[F::Boredom].active()) emotions->getBoredom = scaled(F::Boredom);
		report(F::Fear, emotions->getFear);
		report(F::Anger, emotions->getAnger);
		report(F::Boredom, emotions->getBoredom);
	}
	if (frame[F::Action].active())
		perform(creature, frame[F::Action]);
	else if (frame[F::Animation].active())
		perform(creature, frame[F::Animation]);
}
} // namespace bw2
