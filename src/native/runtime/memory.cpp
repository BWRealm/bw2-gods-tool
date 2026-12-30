#include "bridge.h"

namespace gameMemory {
void __cdecl writeBytes(DWORD address, const char* bytes, int size) {

	ScopedPageProtection rights(address, size);
	if (rights.acquired) memcpy(reinterpret_cast<void*>(address), bytes, size);
}

bool redirectCall(DWORD addrOffset, DWORD* _Out_ oldCall, void* newCall, bool force) {

	ScopedPageProtection rights((DWORD)GetModuleHandle(NULL) + addrOffset, 5);
	if (rights.acquired) {
		if (force) {
			*(BYTE*)((DWORD)GetModuleHandle(NULL) + addrOffset) = 0xE8;
		} else if (*(BYTE*)((DWORD)GetModuleHandle(NULL) + addrOffset) != 0xE8) {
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
	} else {
		return false;
	}
}

std::string productName(const char* path) {

	std::string result;
	char subblock[MAX_PATH];
	char* description = NULL;

	int dwLen = GetFileVersionInfoSizeA(path, NULL);
	if (!dwLen) return result;
	auto data = std::make_unique<BYTE[]>(dwLen);
	if (!GetFileVersionInfoA(path, NULL, dwLen, data.get())) return result;

	struct LANGANDCODEPAGE {
		WORD wLanguage;
		WORD wCodePage;
	}* lpTranslate;

	UINT cbTranslate = 0;
	if (!VerQueryValue(data.get(), "\\VarFileInfo\\Translation", (LPVOID*)&lpTranslate, &cbTranslate))
		return result;

	for (unsigned int i = 0; i < (cbTranslate / sizeof(LANGANDCODEPAGE)); i++) {
		sprintf_s(subblock, "\\StringFileInfo\\%04x%04x\\ProductName", lpTranslate[i].wLanguage,
		          lpTranslate[i].wCodePage);
		UINT dwBytes;
		if (VerQueryValue(data.get(), subblock, (LPVOID*)&description, &dwBytes)) {
			return std::string(description);
		}
	}
	return result;
}
} // namespace gameMemory
