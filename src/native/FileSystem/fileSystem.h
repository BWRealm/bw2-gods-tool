#pragma once
#include "pch.h"
#include "Mods/mods.h"

namespace assm {
	struct MemRights {
		LPVOID addr;
		DWORD size;
		DWORD old;
		BOOL suc;

		MemRights(DWORD addr, DWORD size) : addr((LPVOID)addr), size(size) {
			suc = VirtualProtect((LPVOID)addr, size, PAGE_READWRITE, &old);
		}
		~MemRights() {
			if (suc == TRUE) {
				VirtualProtect(addr, size, old, NULL);
			}
		}
	};

	void __cdecl Patch_(DWORD address, const char* bytes, int size);

	bool RedirectCall(DWORD addrOffset, DWORD* _Out_ oldCall, void* newCall, bool force = false);
}

class FileSystem
{
public:
	std::string __thiscall GetFileProductName(char* FileName);
};
extern FileSystem fileSystem;
