#include "bridge.h"

namespace bw2 {
namespace {
// Both x86 processes map the same binary. Only POD data crosses the boundary.
// Never hold this lock across a game call. The game skips a busy frame.
#pragma section(".bw2", read, write, shared)
struct Channel {
	volatile LONG busy;
	DWORD ready;
	uint64_t heartbeat;
	uint64_t lastFrame;
	bool expired;
	Session session;
};
__declspec(allocate(".bw2")) Channel channel{};
class Guard {
	bool locked = false;

  public:
	explicit Guard(int attempts = 1) {
		while (attempts-- > 0) {
			if (InterlockedCompareExchange(&channel.busy, 1, 0) == 0) {
				locked = true;
				break;
			}
			if (attempts) SwitchToThread();
		}
	}
	~Guard() {
		if (locked) InterlockedExchange(&channel.busy, 0);
	}
	explicit operator bool() const { return locked; }
	Guard(const Guard&) = delete;
	Guard& operator=(const Guard&) = delete;
};
} // namespace

#define API extern "C" __declspec(dllexport) int __cdecl
API ProtocolVersion() { return 1; }

API GameProcess() {
	Guard lock(32);
	return lock ? static_cast<int>(channel.ready) : -1;
}

API OpenSession(DWORD pid) {
	Guard lock(64);
	if (!lock || (pid && pid != channel.ready)) return 0;
	channel.session.open(pid);
	channel.lastFrame = 0;
	channel.expired = false;
	channel.heartbeat = GetTickCount64();
	return 1;
}

API Submit(const Command* command) {
	Guard lock(64);
	return lock && command && channel.session.send(*command);
}

API ReadStats(int* output, int length) {
	Guard lock(32);
	if (!lock || !output || length != featureCount) return 0;
	if (!channel.session.pid) return channel.expired ? -1 : 0;
	channel.heartbeat = GetTickCount64();
	if (!channel.lastFrame || channel.heartbeat - channel.lastFrame > 1500) return 0;
	std::copy(channel.session.stats.begin(), channel.session.stats.end(), output);
	return 1;
}

void markReady() {
	Guard lock(128);
	if (lock) channel.ready = GetCurrentProcessId();
}

void processTurn(GGame* game) {
	static Frame frame;
	const auto previous = frame.generation;
	bool active;
	{
		Guard lock;
		if (!lock) return;
		auto& session = channel.session;
		const DWORD pid = GetCurrentProcessId();
		if (session.pid == pid && GetTickCount64() - channel.heartbeat > 5000) {
			session.open(0);
			channel.expired = true;
		}
		// A reconnect may arrive before a turn observed the disconnect.
		// Release old holds first, leaving the new commands in the queue.
		active = session.pid == pid && (!previous || previous == session.generation);
		if (active) {
			if (!game || game->quitTheGame) return;
			session.transfer(pid, frame);
		}
	}
	if (!active) {
		if (previous) {
			if (game && !game->quitTheGame && frame[F::Influence].active())
				GGame::SetDebugGathering(game, false);
			resetPlayer(frame);
			frame = {};
		}
		return;
	}
	auto* player = GGame::GetPlayer(game, 0);
	if (!player) {
		frame.finish();
		return;
	}
	frame.stats.fill(0);
	if (frame[F::Land].active()) {
		const auto& command = frame[F::Land];
		static char name[32];
		sprintf_s(name, "Land%0*d.bwe", command.option, command.value);
		frame.finish();
		GGame::StartPlaygroundGame(game, name);
		return; // A map change invalidates all borrowed objects.
	}
	if (frame[F::Hotkeys].active()) applyShortcuts(frame);
	if (frame[F::CrashDumps].active()) CrashHandler__Initialise(MiniDumpWithIndirectlyReferencedMemory);
	applyPlayer(game, player, frame);
	if (!frame[F::CreatureType].active()) applyCreature(player->getGCreature, frame);
	applyWorld(game, player, frame);
	frame.finish();
	Guard lock;
	if (lock && channel.session.generation == frame.generation) {
		channel.session.stats = frame.stats;
		channel.lastFrame = GetTickCount64();
	}
}
} // namespace bw2
