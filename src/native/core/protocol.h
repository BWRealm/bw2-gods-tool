#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <type_traits>

namespace bw2 {
enum class Feature : int32_t {
	PlayerAlignment,
	Mana,
	Impressiveness,
	Tribute,
	Tribe,
	Colour,
	Birth,
	Influence,
	Roads,
	FemaleSoldiers,
	FreeWonders,
	Mines,
	Resources,
	HideBanners,
	CreatureType,
	Army,
	MeleeLevel,
	RangedLevel,
	SiegeLevel,
	Land,
	Lightning,
	Windowed,
	Freeze,
	CreatureAlignment,
	Fatness,
	Muscle,
	Size,
	Hair,
	Age,
	Health,
	Energy,
	Fear,
	Anger,
	Boredom,
	Animation,
	Action,
	Spawn,
	Effect,
	Rotate,
	Demolish,
	Hotkeys,
	Debug,
	CrashDumps,
	TownPopulation,
	Technology,
	Soldiers,
	Count
};
enum class Mode : int32_t { Empty, Once, Hold, Release };
constexpr size_t indexOf(Feature id) { return static_cast<size_t>(id); }
constexpr size_t featureCount = indexOf(Feature::Count);

// Each feature has its own slot. The last three fields carry army details,
// entity details or the effect's scale and duration, never shared scratch space.
struct Command {
	Feature id{};
	Mode mode{};
	int32_t value{}, option{}, owner{}, location{};
	bool active() const { return mode == Mode::Once || mode == Mode::Hold; }
};
static_assert(sizeof(Command) == 24);

constexpr bool between(int n, int low, int high) { return low <= n && n <= high; }

inline bool valid(const Command& c) {
	using F = Feature;
	const int n = c.value;
	const bool slider = c.id <= F::Impressiveness || (c.id >= F::CreatureAlignment && c.id <= F::Boredom);
	const bool toggle = (c.id >= F::Birth && c.id <= F::HideBanners) || c.id == F::Lightning ||
	                    c.id == F::Freeze || c.id == F::Rotate || c.id == F::Demolish || c.id == F::Debug ||
	                    c.id == F::Hotkeys;
	if (c.id < F::PlayerAlignment || c.id >= F::TownPopulation) return false;
	if (c.mode == Mode::Release) return slider || toggle;
	if (toggle) return c.mode == Mode::Hold;
	if (c.mode != Mode::Once && !(slider && c.mode == Mode::Hold)) return false;
	switch (c.id) {
	case F::PlayerAlignment:
	case F::CreatureAlignment:
		return between(n, -100, 100);
	case F::Mana:
		return between(n, 0, 50000);
	case F::Impressiveness:
		return between(n, 0, 100000);
	case F::Tribute:
		return between(n, -1000000000, 1000000000);
	case F::Tribe:
		return between(n, 0, 4);
	case F::Colour:
		return between(n, 0, 3);
	case F::CreatureType:
	case F::MeleeLevel:
	case F::RangedLevel:
	case F::SiegeLevel:
		return between(n, 0, 9);
	case F::Army:
		return between(c.owner, 0, 4) && between(c.location, 0, 1) &&
		       (n == 104 ? c.option == 0 : between(n, 0, 103) && between(c.option, 1, 150));
	case F::Land:
		return between(n, 0, 999999999) && between(c.option, 0, 9);
	case F::Windowed:
		return n == 0 || n == 1;
	case F::Size:
		return between(n, 35, 100);
	case F::Hair:
		return between(n, 0, 300);
	case F::Animation:
	case F::Action:
		return between(n, 0, c.id == F::Animation ? 306 : 297) && between(c.option, 1, 30);
	case F::Spawn:
		if (!between(c.owner, 0, 4)) return false;
		switch (n) {
		case 2:
			return between(c.option, 0, 174);
		case 4:
		case 5:
			return between(c.option, 0, 78);
		case 12:
			return between(c.option, 0, 8);
		default:
			return false;
		}
	case F::Effect:
		return between(n, 1, 484) && c.option == 1 && between(c.owner, 1, 60);
	case F::CrashDumps:
		return true;
	default:
		return slider && between(n, 0, 100);
	}
}

inline int readNumber(double number, int scale = 1) {
	const auto rounded = std::round(number * scale);
	return rounded >= INT32_MIN && rounded <= INT32_MAX ? static_cast<int>(rounded) : 0;
}

inline bool roadReady(int capacity, int start, int count) {
	return between(capacity, 1, 1 << 20) && between(start, 0, capacity - 1) && between(count, 1, capacity);
}

struct Shake {
	uint64_t deadline{};
	void start(uint64_t now) { deadline = now + 450; }
	bool expired(uint64_t now) {
		if (!deadline || now < deadline) return false;
		deadline = 0;
		return true;
	}
};

using Slots = std::array<Command, featureCount>;
using Stats = std::array<int32_t, featureCount>;
struct Frame {
	uint32_t generation{};
	Slots controls{};
	Stats stats{};
	Command& operator[](Feature id) { return controls[indexOf(id)]; }
	void finish() {
		for (auto& slot : controls)
			if (slot.mode != Mode::Hold) slot.mode = Mode::Empty;
	}
};

struct Session {
	uint32_t pid{}, generation{};
	Slots pending{};
	Stats stats{};
	void open(uint32_t target) {
		++generation;
		pid = target;
		pending = {};
		stats = {};
	}
	bool send(Command command) {
		if (!pid || !valid(command)) return false;
		using F = Feature;
		if (command.active() && (command.id == F::Rotate || command.id == F::Demolish)) {
			const auto other = command.id == F::Rotate ? F::Demolish : F::Rotate;
			pending[indexOf(other)] = {other, Mode::Release};
		}
		pending[indexOf(command.id)] = command;
		return true;
	}
	bool transfer(uint32_t target, Frame& game) {
		if (!pid || target != pid) return false;
		if (game.generation != generation) {
			game = {};
			game.generation = generation;
		}
		for (auto& next : pending) {
			if (next.mode != Mode::Empty && valid(next)) game[next.id] = next;
			next = {};
		}
		return true;
	}
};
static_assert(std::is_trivially_copyable_v<Session>);
} // namespace bw2
