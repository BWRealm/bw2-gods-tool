#include "pch.h"
#include "Mods/mods.h"

#include "string.h"
using namespace std;

namespace assm {
	void __cdecl Patch_(DWORD address, const char* bytes, int size) {

		DWORD oldprotect;
		VirtualProtect((PVOID)address, size, PAGE_EXECUTE_READWRITE, &oldprotect);
		memcpy((PVOID)address, (BYTE*)bytes, size);
		VirtualProtect((PVOID)address, size, oldprotect, &oldprotect);
	}

	bool RedirectCall(DWORD addrOffset, DWORD* _Out_ oldCall, void* newCall, bool force) {

		MemRights rights((DWORD)GetModuleHandle(NULL) + addrOffset, 5);
		if (rights.suc) {
			if (force) {
				*(BYTE*)((DWORD)GetModuleHandle(NULL) + addrOffset) = 0xE8;
			}
			else if (*(BYTE*)((DWORD)GetModuleHandle(NULL) + addrOffset) != 0xE8) {
				return false;
			}
			DWORD* addrPtr = (DWORD*)((DWORD)GetModuleHandle(NULL) + addrOffset + 1);
			DWORD jumpOffset = (DWORD)GetModuleHandle(NULL) + addrOffset + 5;
			if (oldCall) {
				*oldCall = jumpOffset + *addrPtr;
			}
			DWORD rel = (DWORD)(newCall)-jumpOffset;
			*addrPtr = rel;
			return true;
		}
		else {
			return false;
		}
	}
}

FileSystem fileSystem;

std::string __thiscall FileSystem::GetFileProductName(char* FileName) {

	std::string Result;
	char subblock[MAX_PATH];
	char* description = NULL;

	int dwLen = GetFileVersionInfoSizeA(FileName, NULL);
	if (!dwLen)
		return Result;
	auto* sKey = new BYTE[dwLen];
	std::unique_ptr<BYTE[]> skey_automatic_cleanup(sKey);
	if (!GetFileVersionInfoA(FileName, NULL, dwLen, sKey))
		return Result;

	struct LANGANDCODEPAGE {
		WORD wLanguage;
		WORD wCodePage;
	} *lpTranslate;

	UINT cbTranslate = 0;
	if (!VerQueryValue(sKey, "\\VarFileInfo\\Translation", (LPVOID*)&lpTranslate, &cbTranslate))
		return Result;

	for (unsigned int i = 0; i < (cbTranslate / sizeof(LANGANDCODEPAGE)); i++)
	{
		sprintf_s(subblock, "\\StringFileInfo\\%04x%04x\\ProductName", lpTranslate[i].wLanguage, lpTranslate[i].wCodePage);
		UINT dwBytes;
		if (VerQueryValue(sKey, subblock, (LPVOID*)&description, &dwBytes)) {
			std::string Result(description);
			return Result;
		}
	}
	return Result;
}
