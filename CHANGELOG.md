# Changelog

## 0.7.1

- Restore the eight original spoken lines when clicking the advisors. Keep the shortcut sheet under Help.
- Resize the classic three-column workspace with the window. Keep scrolling available on smaller displays.
- Separate the menu, profile and game controls. Give the two hand actions room to display together.

## 0.7.0

First public build of the modernized editor. The original code and interface are by Egerion.

- Distribute one x86 EXE with a verified embedded game library and both license notices.
- Keep the original three-column controls, GT icon, hotkey sheet and light and dark themes. Allow smaller windows to scroll.
- Replace overlapping shared arrays with bounded commands. Keep effect and object data separate, and keep army creation independent of level changes.
- Guard missing towns, town centres, owners, hands, creatures and failed creations. Stop processing borrowed objects after a land change.
- Remove an invalid iterator in the camera effect, check road buffer bounds and stop unloading code during active callbacks.
- Correct the mine option, boredom lock, fear shortcut, action selection and effect parameters. Reject invalid tribute input.
- Keep profile reads free of writes. Back up settings before an explicit save and reject changes over a newer file.
- Remove the embedded service credential, telemetry, remote announcements and bundled game audio. The advisor image opens the hotkey sheet.
- Add native and managed tests, Windows CI, contribution guidance and an AI self-review checklist.
