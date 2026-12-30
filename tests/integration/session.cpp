#include "check.h"
#include "core/protocol.h"
using namespace bw2;

int main() {
	using F = Feature;
	using M = Mode;
	Session ui{};
	Frame game{};
	CHECK(!ui.send({F::Mana, M::Once, 20}));
	ui.open(42);
	CHECK(ui.send({F::Spawn, M::Once, 2, 134, 4}));
	CHECK(ui.send({F::Effect, M::Once, 286, 1, 5}));
	CHECK(ui.send({F::Army, M::Once, 32, 100, 2, 1}));
	CHECK(ui.send({F::MeleeLevel, M::Once, 7}));
	CHECK(ui.send({F::Rotate, M::Hold}));
	CHECK(ui.send({F::Boredom, M::Hold, 70}));
	CHECK(!ui.send({F::Spawn, M::Once, 99, 0, 0}));
	CHECK(!ui.transfer(41, game));
	CHECK(ui.transfer(42, game));
	CHECK(game[F::Spawn].option == 134 && game[F::Spawn].owner == 4);
	CHECK(game[F::Effect].value == 286 && game[F::Effect].owner == 5);
	CHECK(game[F::Army].location == 1 && game[F::Army].owner == 2);
	CHECK(game[F::MeleeLevel].value == 7);
	CHECK(game[F::Rotate].active() && !game[F::Anger].active());
	CHECK(game[F::Boredom].active());
	game[F::Windowed] = {F::Windowed, M::Once, 1};
	game.finish();
	// Keyboard shortcuts cycle from the last selection without applying it twice.
	CHECK(!game[F::Windowed].active());
	CHECK(game[F::Windowed].value == 1);
	CHECK(ui.transfer(42, game));
	CHECK(!game[F::Spawn].active() && !game[F::Effect].active());
	CHECK(game[F::Rotate].active() && game[F::Boredom].active());
	CHECK(ui.send({F::Demolish, M::Hold}));
	CHECK(ui.send({F::Boredom, M::Release}));
	CHECK(ui.transfer(42, game));
	CHECK(!game[F::Rotate].active() && game[F::Demolish].active());
	CHECK(!game[F::Boredom].active());
	ui.open(0);
	CHECK(!ui.transfer(42, game));
	ui.open(42);
	CHECK(ui.transfer(42, game));
	CHECK(!game[F::Demolish].active());
	std::cout << "Session, command isolation, one-shot, lock and restart passed\n";
}
