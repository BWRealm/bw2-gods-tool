#pragma once

namespace assm {
struct MemRights {
	LPVOID addr;
	DWORD size;
	DWORD old;
	BOOL suc;

	MemRights(DWORD addr, DWORD size) : addr((LPVOID)addr), size(size) {
		suc = VirtualProtect((LPVOID)addr, size, PAGE_EXECUTE_READWRITE, &old);
	}
	~MemRights() {
		if (suc == TRUE) {
			DWORD ignored;
			VirtualProtect(addr, size, old, &ignored);
			FlushInstructionCache(GetCurrentProcess(), addr, size);
		}
	}
};

void __cdecl Patch_(DWORD address, const char* bytes, int size);

bool RedirectCall(DWORD addrOffset, DWORD* _Out_ oldCall, void* newCall, bool force = false);
} // namespace assm

class FileSystem {
  public:
	std::string __thiscall GetFileProductName(char* FileName);
};
extern FileSystem fileSystem;
