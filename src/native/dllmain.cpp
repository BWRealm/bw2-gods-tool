#include "bridge.h"

static_assert(sizeof(void*) == 4, "Black & White 2 requires the Win32 ABI");

// Keep version queries and game setup outside the loader lock.
BOOL WINAPI DllMain(HMODULE, DWORD reason, LPVOID) {
	if (reason == DLL_PROCESS_ATTACH) {
		HANDLE worker = CreateThread(nullptr, 0, bw2::initializeGame, nullptr, 0, nullptr);
		if (worker) CloseHandle(worker);
	}
	return TRUE;
}
