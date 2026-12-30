#pragma once

namespace gameMemory {
struct ScopedPageProtection {
	LPVOID addr;
	DWORD size;
	DWORD old;
	BOOL acquired;

	ScopedPageProtection(DWORD addr, DWORD size) : addr((LPVOID)addr), size(size) {
		acquired = VirtualProtect((LPVOID)addr, size, PAGE_EXECUTE_READWRITE, &old);
	}
	~ScopedPageProtection() {
		if (acquired == TRUE) {
			DWORD ignored;
			VirtualProtect(addr, size, old, &ignored);
			FlushInstructionCache(GetCurrentProcess(), addr, size);
		}
	}
};

void __cdecl writeBytes(DWORD address, const char* bytes, int size);

bool redirectCall(DWORD addrOffset, DWORD* _Out_ oldCall, void* newCall, bool force = false);
std::string productName(const char* path);
} // namespace gameMemory
