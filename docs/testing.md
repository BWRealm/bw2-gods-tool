# Verification

## Automated coverage

The native unit suite checks command IDs, ranges, optional values, numeric conversion, the road buffer and camera expiry. The session test checks simultaneous commands, lock release and reconnects. The Win32 fixture links the real turn processor with stub game objects and checks the offsets it relies on. A separate x86 process sends commands through the shared channel and checks the returned statistics. The fixture never starts the game.

Managed tests cover profile encoding, missing settings, write conflicts, backups, command mapping and embedded resource verification. The Windows suite loads the actual x86 bridge, refuses an unrelated executable and exercises both themes and small-window scrolling. CI uploads the screenshots separately from the EXE.

The Windows regression suite exercises a real maximize and restore cycle after scrolling. It also lays out off-screen controls at 998 × 683, 1366 × 704 and 1920 × 1040, opens each menu and checks sibling bounds. The wide previews render each control from its actual bounds because the runner has a smaller desktop.

The voice tests load each of the original eight embedded WAV files with SoundPlayer. They invoke the advisor picture's click handler and capture the selected streams instead of requiring audio hardware. For an audible check, click either advisor, then click again during a line. The new line should interrupt the old one. Confirm that **Help → Hotkey Map** still opens the shortcut sheet.

For a local address and undefined behavior sanitizer run with Clang, use a separate build directory.

```sh
cmake -S . -B build-sanitize -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-sanitize
ctest --test-dir build-sanitize --output-on-failure
```

## Regression cases

The original effect writer addressed row 5, column 10 of a 5 by 4 array. UndefinedBehaviorSanitizer reported an out-of-bounds access when the isolated writer ran. This establishes a memory error. A crash dump or live reproduction would be needed to attribute a particular game crash to it.

| Failure | Regression coverage |
| --- | --- |
| Effect and object payloads overlap | [Session test](../tests/integration/session.cpp) submits both and checks their distinct values after a transfer. |
| Invalid selections reach the game | [Protocol tests](../tests/unit/protocol.cpp) check numeric limits. [Managed tests](../tests/managed/CoreTests.cs) check ID translation and effect duration. |
| Missing game objects or a failed spawn | [Windows fixture](../tests/integration/game.cpp) simulates a missing hand, town, opponent and town centre, then returns a failed creation. |
| Controls are cut off at startup | [Form tests](../tests/managed/WindowsTests.cs) measure the first layout, both hand actions and small-window scrollbars. [Resize tests](../tests/managed/EditorRegressionTests.cs) check expanded layouts and the advisor button. |

## Manual game checks

Use a disposable profile and back up saves. Record the Windows build, display scale, game executable version, Fan Patch version and active mods. Avoid saving over a campaign.

1. Check both themes at 100%, 125% and 150% scaling. Verify keyboard traversal, scrolling, the help sheet and the diagnostic window.
2. Start the supported game. Connect in a land and check that stats update. Verify the editor stays responsive on pause, reload and game exit.
3. Test a land with no town, no creature and no opposing player. Try creating a platoon and assigning a building to the missing owner.
4. Try separate and simultaneous object, effect, level and army commands. Confirm a one-time edit runs once. Lock boredom and check that anger remains independent.
5. Test roads at zero length and changing angles. Toggle rotation and demolition without targeting a building. Check mine depletion separately from resource piles.
6. Disconnect with locks active. Reconnect, close the editor first, then close the game first in another session. Verify that no old command is replayed.
7. Repeat startup and a short game session on Windows 7 SP1 with .NET Framework 4.8. Record any missing imports or runtime warnings.

Report reproducible failures using the issue template. Keep full dumps, private paths, saves and commercial files off the issue tracker.
