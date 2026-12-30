# Contributing

Bug reports, documentation fixes, accessibility improvements and pull requests are welcome. Open an issue to discuss support for a new game build before changing the native layouts.

1. Fork the repository and branch from `main`. Keep changes focused and explain the effect on players.
2. Read [AGENTS.md](AGENTS.md). For a behavior change, write a failing test first, fix the problem, then refactor. Add a regression case for each bug.
3. Run the focused checks below and review your staged and committed diffs. Open a pull request with the evidence, remaining risks and any manual game checks. Drafts are welcome if Windows CI is still pending.
4. A maintainer reviews the diff and the Windows checks before merging. AI review is advisory. Contributors remain responsible for the code they submit.

## Tests

Run the portable C++ suites with CMake 3.24+ and a C++17 compiler. On Windows use the complete [build script](scripts/build.ps1) in PowerShell 7.3+ with Visual Studio 2022, the C++ desktop workload, .NET 8 SDK or newer and the .NET Framework 4.8 targeting pack.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
dotnet run --project tests/managed -- --noresult
```

On Linux and macOS the last command uses .NET 8 for the portable managed tests. The shipping app uses .NET Framework 4.8. On Windows run `./scripts/build.ps1` instead. The tests use temporary profile directories and a simulated game state. Never include commercial game files or personal saves in a test.

## Self-review

Inspect `git diff --check` and `git diff origin/main...HEAD`. For AI-assisted changes, run a separate review using the [review prompt](.github/prompts/self-review.prompt.md). With Codex CLI, run `./scripts/self-review.ps1` after committing your work. The script uses your local Codex configuration and submits the diff for review. Only use it for material you can share. A manual pass using the same checklist works for contributors who do not use AI.

Fix confirmed findings with tests and run the checks again. Summarize the outcome in the pull request. Never paste private logs or keys. Do not include generated executables, copied game resources or binary dependencies. Contributions are submitted under [GPL-3.0-only](LICENSE).
