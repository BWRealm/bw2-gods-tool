#include "bridge.h"

namespace bw2 {
void applyShortcuts(Frame& frame) {
	DWORD process = 0;
	GetWindowThreadProcessId(GetForegroundWindow(), &process);
	if (process != GetCurrentProcessId()) return;
	const bool creature = (GetAsyncKeyState(VK_RCONTROL) & 0x8000) != 0;
	if (!creature && !(GetAsyncKeyState(VK_LCONTROL) & 0x8000)) return;
	auto pressed = [](int digit) {
		const auto row = GetAsyncKeyState('0' + digit);
		const auto pad = GetAsyncKeyState(VK_NUMPAD0 + digit);
		return ((row | pad) & 1) != 0;
	};
	auto cycle = [&](F id, int step, int low, int high) {
		auto& slot = frame[id];
		const int next = slot.value + step;
		slot = {id, slot.mode == Mode::Hold ? Mode::Hold : Mode::Once, between(next, low, high) ? next : low};
	};
	if (creature) {
		const F fields[] = {F::CreatureAlignment,
		                    F::Fatness,
		                    F::Muscle,
		                    F::Size,
		                    F::Hair,
		                    F::Health,
		                    F::Fear,
		                    F::Anger,
		                    F::Boredom};
		for (int i = 0; i < 9; ++i) {
			const F id = fields[i];
			if (pressed(1 + i))
				cycle(id, 5,
				      id == F::Size                ? 35
				      : id == F::CreatureAlignment ? -100
				      : id == F::Health            ? 20
				                                   : 0,
				      id == F::Hair ? 300 : 100);
		}
		if (pressed(0)) cycle(F::CreatureType, 1, 0, CREATURE_TYPE_LAST - 1);
	} else {
		if (pressed(1)) cycle(F::PlayerAlignment, 5, -100, 100);
		if (pressed(2)) cycle(F::Mana, 1000, 0, 50000);
		if (pressed(3)) cycle(F::Tribe, 1, 0, TRIBE_TYPE_LAST - 1);
		if (pressed(4)) cycle(F::Colour, 1, 0, 3);
		const F toggles[] = {F::Lightning, F::Influence, F::Birth, F::Roads};
		for (int i = 0; i < 4; ++i) {
			F id = toggles[i];
			if (pressed(5 + i)) frame[id] = {id, frame[id].active() ? Mode::Release : Mode::Hold};
		}
		if (pressed(0)) cycle(F::Windowed, 1, 0, 1);
	}
}
} // namespace bw2
