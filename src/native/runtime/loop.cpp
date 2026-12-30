#include "bridge.h"

namespace bw2 {
void markReady();
namespace {
auto originalTurn = reinterpret_cast<void(__thiscall*)(GGame*)>(0x005F9350);
void __fastcall onTurn(GGame* game, int) {
	processTurn(game);
	originalTurn(game);
}
} // namespace

DWORD WINAPI initializeGame(void*) {
	char path[MAX_PATH]{};
	const DWORD length = GetModuleFileNameA(nullptr, path, MAX_PATH);
	if (!length || length >= MAX_PATH || reinterpret_cast<DWORD>(GetModuleHandle(nullptr)) != 0x00400000 ||
	    fileSystem.GetFileProductName(path) != "Black & White 2(tm)")
		return 0;
	if (DetourTransactionBegin() != NO_ERROR) return 1;
	if (DetourUpdateThread(GetCurrentThread()) != NO_ERROR ||
	    DetourAttach(reinterpret_cast<PVOID*>(&originalTurn), reinterpret_cast<PVOID>(onTurn)) != NO_ERROR) {
		DetourTransactionAbort();
		return 1;
	}
	if (DetourTransactionCommit() != NO_ERROR) return 1;
	// The trampoline must live until game exit. Disable only turns off the session.
	markReady();
	return 0;
}
} // namespace bw2
