// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"

char fileName[MAX_PATH];

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH) {

        fileName[MAX_PATH];
        GetModuleFileNameA(NULL, fileName, sizeof(fileName));
        if (fileSystem.GetFileProductName(fileName) == BW2productName) {
            CloseHandle(
                CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)MainThread, hModule, 0, NULL)
            );
        }
    }
    return TRUE;
}
