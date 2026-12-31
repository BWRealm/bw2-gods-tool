# BW2 God's Tool

[![Windows x86](https://github.com/BWRealm/bw2-gods-tool/actions/workflows/windows.yml/badge.svg)](https://github.com/BWRealm/bw2-gods-tool/actions/workflows/windows.yml)
[![License](https://img.shields.io/badge/license-GPLv3-blue)](LICENSE)

An offline editor for **Black & White 2 (2005)** by Egerion. Change player and creature attributes, create armies, place objects, trigger effects and manage game profiles from the original three-column WinForms interface.

**[Download the Windows executable](https://github.com/BWRealm/bw2-gods-tool/releases/latest)** · [Changes](CHANGELOG.md) · [Contribute](CONTRIBUTING.md)

![The original editor in light mode](docs/editor.png)

[Dark theme](docs/editor-dark.png) · [Wide layout at 1920 × 1040](docs/editor-wide.png)

## Run the editor

1. Back up your saves. Use a separate profile when testing new edits.
2. Download the file ending in `-win-x86.exe` from Releases. No installer or separate DLL is required.
3. Start Black & White 2 and load a land. Alternatively use **Set .exe Path** and **Launch BW2** in the left panel.
4. Check **Enable Cheats**. Wait for **In game** before applying changes. A lock holds the selected value over subsequent turns.
5. Uncheck **Enable Cheats** before closing. Restart the game before changing editor versions.

Click the advisors in the bottom left to hear a random line from the original editor. Use **Options** to switch themes and **Help → Hotkey Map** for the shortcut sheet. Enable hotkeys in the left panel. They apply while the game has focus.

- **Profiles** — Close the game before choosing **Save profile**. The previous game settings are kept in `Settings.ini.bak`.
- **Visual effects** — Select an effect. The next fields set scale (currently 1) and duration (1–60 seconds). Place the hand over the target before choosing **Create**.
- **Rotate under hand** and **Delete under hand** stay active until unchecked. Enable only one at a time.

## Compatibility

- The target is Windows 7 SP1 or later, with [.NET Framework 4.8](https://learn.microsoft.com/en-us/dotnet/framework/get-started/system-requirements). The x86 editor runs on 32-bit Windows and under WOW64. Windows 7 itself is out of support.
- The reference setup is the base game with Fan Patch 1.42. The editor checks the base game's product, description and 1.2.0.0 version metadata. Other builds and expansions may use incompatible layouts. Matching metadata cannot guarantee compatibility with a modified executable.
- Windows CI checks a simulated game, the real editor and its embedded library on Windows Server 2022. A full game session and Windows 7 hardware remain manual checks. See the [test guide](docs/testing.md).

## What the EXE does

The editor makes no background network requests. Community links open in your browser when clicked. On connection it verifies its embedded native library and caches a copy under `%LOCALAPPDATA%\BWRealm\GodsTool\native\<sha256>`. The game needs a real file to load. The library stays mapped until the game exits so callbacks cannot return into unloaded code. Disconnect stops the editor session. Some changes, including created units, can persist in saves.

The executable is unsigned. Use the release's `SHA256SUMS.txt` to check the download, for example with `certutil -hashfile <file.exe> SHA256`. To uninstall, close the game and editor, delete the EXE and remove `%LOCALAPPDATA%\BWRealm\GodsTool`. Leave your game profiles intact.

## Build and test

On Windows install Visual Studio 2022 with Desktop development with C++, CMake 3.24+, the .NET Framework 4.8 targeting pack, a .NET 8 or newer SDK and PowerShell 7.3+. Run this from the repository root.

```powershell
./scripts/build.ps1
```

The script compiles Microsoft Detours from a pinned, checksum-verified source archive, builds the native bridge with the static C++ runtime, embeds it in the editor and runs the tests. It launches the packaged EXE in an empty temporary directory. Release files appear in `dist/`.

| Directory | Purpose |
| --- | --- |
| `src/editor` | WinForms UI, profiles, game selection and native interop |
| `src/native/core` | Portable validation and session state |
| `src/native/game_api` | Version-specific x86 game layouts and identifiers |
| `src/native/runtime` | Game turn callbacks and controls |
| `tests` | Portable unit tests, game fixtures and Windows integration tests |

## License and credits

The editor code is licensed under [GPL-3.0-only](LICENSE). Microsoft Detours is distributed under the [MIT license](https://github.com/microsoft/Detours/blob/e4bfd6b03e50de46b47abfbd1e46b384f0c5f833/LICENSE.md). Both notices are accessible from **Help → About**. This independent fan project is unaffiliated with Lionhead Studios or Electronic Arts. The original game, the eight advisor voice clips, related artwork, names and third-party logos belong to their respective owners. The code license grants no rights to those assets.
