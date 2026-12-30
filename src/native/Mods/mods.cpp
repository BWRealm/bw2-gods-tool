#include "pch.h"

Mods myMod;
Mods* myModPtr = &myMod;
GGame* GGameInstance = nullptr ? (GGame*)(char*)*(int*)myPlayerPtr->myGamePtr : nullptr;

void __fastcall GGame__ProcessTurn_Detour(GGame* game, int edx) {

	GGameInstance = game;
	myModPtr->Mods::Process();
	GGame__ProcessTurn(game);
}

void __fastcall MenuSystem__ProcessFrontEnd_Detour(GGMenuSystem* globalMenuSystem, int edx) {

	myModPtr->Mods::SetWindowedMode();
	MenuSystem__ProcessFrontEnd(globalMenuSystem);
}

void __thiscall Mods::StreetFormatInit(bool isActive) {

	streetMouseLoc = (loc*)(this->handle + 0x154DFD0);
	bw2Alloc = (decltype(bw2Alloc))(this->handle + 0x6D34B9);
	bw2EnlargeLocDequeue = (decltype(bw2EnlargeLocDequeue))(this->handle + 0x1FF400);
	bw2GetLocationY = (decltype(bw2GetLocationY))(this->handle + 0x5F3050);

	if (isActive)
		assm::RedirectCall(0x1DE92A, &StreetFormatTick_Orig, (&StreetFormatTickAsm), true);
	else
		assm::RedirectCall(0x1DE92A, NULL, (void*)0x005DE060, true);
}

void __thiscall Mods::SetWindowedMode() {

	bool screenState = (bool)P_CHEAT_TYPE[PLAYER::CHEAT_INFO::WINDOWED_MODE][PLAYER::CHEAT_INFO::AMOUNT];

	*(bool*)GLHScreen::RunInMSWindow_int__currently_changing_mode = false;
	if (screenState) {
		GLHScreen::RunInMSWindow((GLHScreen*)this->myLHScreenPtr, true);
	}
	else if (!screenState) {
		GLHScreen::RunInMSWindow((GLHScreen*)this->myLHScreenPtr, false);
	}
}

void __thiscall Mods::CrashHandler() {

	CrashHandler__Initialise(MiniDumpWithIndirectlyReferencedMemory);
	CRASH_HANDLER = false;
}

void __thiscall Mods::StartPlaygroundGame(const CHAR* mapName) {

	GGame::StartPlaygroundGame(GGameInstance, mapName);
}

BOOL __thiscall Mods::IsGameInLoop() {

	try {
		GameEntity game = this->myPlayerPtr->myGamePtr;
		if (*(bool*)(game + 0x4E1790))
			return FALSE;
		else
			return TRUE;
	}
	catch (...) {
		return FALSE;
	}
}

BOOL __thiscall Mods::IsGameRunning() {

	try {
		if (*(int*)this->MenuSystem__IsGamePausedForMenu == 0)
			return TRUE;
		else
			return FALSE;
	}
	catch (...) {
		return FALSE;
	}
}

void __thiscall Mods::Process() {

	this->SetWindowedMode();
	this->myPlayerPtr->Player::Process();
	this->myPlayerPtr->myCreaturePtr->Creature::Process();
	this->myEntityPtr->Entity::Process();
	this->myPlayerPtr->CameraShakeBean::ProcessBeans();

	if (HOTKEYS)
		this->Hotkeys();
	if (CRASH_HANDLER)
		this->CrashHandler();
}

void __thiscall Mods::DetoursProcess(bool isInit) {

	DetourTransactionBegin();
	DetourUpdateThread(GetCurrentThread());

	if (isInit) {
		DETOURS(GGame__ProcessTurn);
		DETOURS(MenuSystem__ProcessFrontEnd);
	}
	else {
		DETOURS_DETACH(GGame__ProcessTurn);
		DETOURS_DETACH(MenuSystem__ProcessFrontEnd);
	}
	if (DetourTransactionCommit() == NO_ERROR)
		this->checkDetours = true;
	else
		this->checkDetours = false;
}

void __cdecl MainThread(HMODULE hModule) {

	myModPtr->DetoursProcess(true);
	myModPtr->StreetFormatInit();

	bool consoleUp{ false };
	FILE* stream;
	RECT r;

	do {
		GAME_LOOP_STATE = myModPtr->Mods::IsGameInLoop();
		GAME_PAUSE_STATE = myModPtr->Mods::IsGameRunning();

		if (consoleUp && DEBUG_MODE) {
			myModPtr->Mods::DebugMode();
		}
		else if (!consoleUp && DEBUG_MODE) {
			AllocConsole();
			freopen_s(&stream, "CONOUT$", "w", stdout);
			HWND hwnd = GetConsoleWindow();
			GetWindowRect(hwnd, &r);
			MoveWindow(hwnd, r.left, r.top, 1250, 1050, TRUE);
			DWORD style = GetWindowLong(hwnd, GWL_STYLE);
			style &= ~WS_MAXIMIZEBOX;
			style &= ~WS_MINIMIZEBOX;
			EnableMenuItem(GetSystemMenu(hwnd, FALSE), SC_CLOSE, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);
			SetWindowPos(hwnd, NULL, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_FRAMECHANGED);
			SetWindowLongA(hwnd, GWL_STYLE, style);
			SetWindowLongA(hwnd, GWL_STYLE, GetWindowLong(hwnd, GWL_STYLE) & ~WS_MAXIMIZEBOX & ~WS_SIZEBOX);
			consoleUp = true;
		}
		else if (consoleUp && !DEBUG_MODE) {
			ShowWindow(GetConsoleWindow(), 0);
			FreeConsole();
			consoleUp = false;
		}
		Sleep(150);
	} while (DLL_ACTIVE);

	myModPtr->myPlayerPtr->CameraShakeBean::TerminateBeans();
	myModPtr->Mods::StreetFormatInit();
	myModPtr->Mods::DetoursProcess(false);

	if (consoleUp) {
		ShowWindow(GetConsoleWindow(), 0);
		FreeConsole();
	}
	FreeLibraryAndExitThread(hModule, 0);
}
