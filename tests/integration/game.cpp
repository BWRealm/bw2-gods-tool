#include "bridge.h"
#include <process.h>
#include "check.h"

namespace bw2 {
void markReady();
extern "C" int __cdecl OpenSession(DWORD pid);
extern "C" int __cdecl ReadStats(int* output, int length);
extern "C" int __cdecl Submit(const Command* command);
} // namespace bw2
using namespace bw2;

// No process attachment or game files. Bind only calls reached by the fixture.
static GPlayer player{};
static GInterface iface{};
static GHandMachine hand{};
static GPlayer* __fastcall getPlayer(void*, int, int id) { return id == 0 ? &player : nullptr; }
static GInterface* __fastcall getInterface(void*, int, int) { return &iface; }
static int created = 0;
static DWORD_PTR __cdecl create(void*, int, int, float, int) {
	++created;
	return 0;
}
static void queue(Command cmd) { CHECK(Submit(&cmd)); }

int main(int argc, char** argv) {
	if (argc == 2 && std::string(argv[1]) == "--editor") {
		Stats snapshot{};
		CHECK(ReadStats(snapshot.data(), static_cast<int>(snapshot.size())));
		CHECK(snapshot[indexOf(F::Mana)] == 123);
		queue({F::RangedLevel, Mode::Once, 5});
		return 0;
	}
	static_assert(offsetof(GPlayer, getGTown) == 115200);
	static_assert(offsetof(GTown, getGTownCenter) == 2624);
	static_assert(offsetof(GCreature, GCreaturePhysical) == 688);
	static_assert(offsetof(GCreaturePhysical, GCreatureStats) == 76);
	static_assert(offsetof(GGame, quitTheGame) == 5117840);
	GGame::GetPlayer = reinterpret_cast<decltype(GGame::GetPlayer)>(&getPlayer);
	GPlayer::GetRealInterface = reinterpret_cast<decltype(GPlayer::GetRealInterface)>(&getInterface);
	GScript::CreateScriptThing = &create;
	auto game = std::make_unique<GGame>();
	GCreature creature{};
	player.getGCreature = &creature;
	player.getMana = 123.0f;
	markReady();
	CHECK(OpenSession(GetCurrentProcessId()));
	Stats stats{};
	CHECK(!ReadStats(stats.data(), 1));
	queue({F::Rotate, Mode::Hold});
	processTurn(game.get()); // no hand or creature body
	iface.getGHandMachine = &hand;
	queue({F::Army, Mode::Once, 1, 10, 0, 0});
	queue({F::Spawn, Mode::Once, 2, 100, 0});
	processTurn(game.get()); // no town
	CHECK(!created);
	GTown town{};
	player.getGTown = &town;
	queue({F::Spawn, Mode::Once, 2, 10, 2});
	processTurn(game.get()); // missing AI owner and town centre
	CHECK(!created);
	queue({F::Spawn, Mode::Once, 4, 7, 0});
	processTurn(game.get()); // game rejects creation
	CHECK(created == 1);
	processTurn(game.get());
	CHECK(created == 1);
	CHECK(ReadStats(stats.data(), static_cast<int>(stats.size())));
	CHECK(stats[indexOf(F::Technology)] == 0 && stats[indexOf(F::Mana)] == 123);
	// A second mapping of this same test executable sees the shared section.
	CHECK(_spawnl(_P_WAIT, argv[0], argv[0], "--editor", nullptr) == 0);
	processTurn(game.get());
	CHECK(game->setGlobalRangedLevel == ARMY_UNIT_TYPE_RANGED_1 + 5);
	CHECK(OpenSession(0));
	processTurn(game.get());
	CHECK(!ReadStats(stats.data(), static_cast<int>(stats.size())));
}
