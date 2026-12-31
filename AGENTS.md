# Working on BW2 God's Tool

Read CONTRIBUTING.md before editing. The WinForms editor and the native DLL ship together. Keep both x86 and preserve the Windows 7 SP1 baseline. Never commit game executables, extracted artwork, save files, secrets or dumps. The only audio exception is the original eight advisor voice clips in src/editor/Resources/Advisors, approved by the maintainer for 0.7.1. Do not add other audio.

## Test-driven development

1. Reproduce each behavioral bug or feature with the smallest failing automated test. Run it and check the failure reason before changing production code.
2. Make the smallest change that passes. Refactor while green. Cover the boundary as well as the happy path.
3. Run the relevant unit and integration suites. Use scripts/build.ps1 on Windows for the release check. Report what ran and what still needs an installed game. Documentation-only changes can use link and spelling checks.

## Coding standards

- Use meaningful domain names and follow .editorconfig. Keep C# nullable analysis enabled. Use PascalCase for types and public members, camelCase for locals. Dispose owned handles and marshal UI changes on the UI thread.
- Use C++17, scoped enums, fixed-width types at the ABI, and RAII. Keep game layout definitions isolated. Never retain borrowed game pointers across turns. Validate IDs, ranges, capacities and optional pointers before access. No game calls from background workers.
- Keep interop declarations and the managed/native contract tests in sync. Explicitly document changes to binary compatibility. Do not raise runtime requirements as part of a tooling update.
- Keep the editor offline. Scope integration to the supported game. Never execute untrusted contributions with privileged tokens.

## Self-review before handoff

Review the entire diff against the base, including CI and packaging. For AI-assisted work, run the review rubric in .github/prompts/self-review.prompt.md in a separate pass, investigate each finding, add regression coverage, and repeat after fixes. State the review scope, remaining risks and actual test evidence. An AI review cannot approve or merge a PR. Never upload private data to a reviewer.
