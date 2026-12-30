#include "check.h"
#include "core/protocol.h"
#include <limits>
using namespace bw2;

int main() {
	using F = Feature;
	using M = Mode;
	CHECK(!valid({static_cast<F>(-1), M::Once}));
	CHECK(!valid({F::Count, M::Once}));
	CHECK(!valid({F::Mana, static_cast<M>(42), 1}));
	CHECK(!valid({F::TownPopulation, M::Once, 1}));
	CHECK(valid({F::PlayerAlignment, M::Hold, -100}));
	CHECK(!valid({F::PlayerAlignment, M::Once, -101}));
	CHECK(!valid({F::Colour, M::Once, -1}));
	CHECK(!valid({F::Colour, M::Once, 4}));
	CHECK(valid({F::CreatureType, M::Once, 9}));
	CHECK(!valid({F::CreatureType, M::Hold, 9}));
	CHECK(valid({F::Size, M::Release}));
	CHECK(!valid({F::Size, M::Once, 34}));
	CHECK(valid({F::Animation, M::Once, 306, 30}));
	CHECK(!valid({F::Animation, M::Once, 307, 1}));
	CHECK(!valid({F::Action, M::Once, -1, 1}));
	CHECK(!valid({F::Action, M::Once, 2, 31}));
	CHECK(valid({F::Army, M::Once, 104, 0, 4, 1}));
	CHECK(!valid({F::Army, M::Once, 104, 50, 4, 1}));
	CHECK(!valid({F::Army, M::Once, 2, 151, 0, 0}));
	CHECK(!valid({F::Army, M::Once, 2, 10, 5, 0}));
	CHECK(valid({F::Spawn, M::Once, 2, 174, 0}));
	CHECK(!valid({F::Spawn, M::Once, 2, -1, 0}));
	CHECK(!valid({F::Spawn, M::Once, 12, 9, 0}));
	CHECK(!valid({F::Spawn, M::Once, 4, 79, 0}));
	CHECK(!valid({F::Spawn, M::Once, 5, 0, -1}));
	CHECK(!valid({F::Spawn, M::Once, 999, 0, 0}));
	CHECK(valid({F::Effect, M::Once, 484, 1, 5}));
	CHECK(!valid({F::Effect, M::Once, 485, 1, 5}));
	CHECK(!valid({F::Effect, M::Once, 1, 0, 0}));
	CHECK(!valid({F::Land, M::Once, -1}));
	CHECK(!valid({F::Tribute, M::Once, INT32_MIN}));
	CHECK(readNumber(0.29f, 100) == 29);
	CHECK(readNumber(std::numeric_limits<float>::quiet_NaN()) == 0);
	CHECK(readNumber(std::numeric_limits<float>::max()) == 0);
	CHECK(readNumber(-0.97f, 100) == -97);
	CHECK(!roadReady(0, 0, 0));
	CHECK(!roadReady(4, 4, 4));
	CHECK(!roadReady(4, 3, 5));
	CHECK(roadReady(8, 7, 4));
	Shake shake;
	CHECK(!shake.expired(500));
	shake.start(100);
	shake.start(200);
	CHECK(!shake.expired(649));
	CHECK(shake.expired(650));
	CHECK(!shake.expired(651));
	std::cout << "Command bounds, stats, road limits and camera lifetime passed\n";
}
