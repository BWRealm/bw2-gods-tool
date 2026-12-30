param([string]$Base = 'origin/main')
$ErrorActionPreference = 'Stop'
Set-Location (Split-Path $PSScriptRoot -Parent)
git rev-parse --verify "$Base^{commit}" | Out-Null
if ($LASTEXITCODE) { throw 'Fetch the base branch or pass -Base with a local ref.' }
if (git status --porcelain) { throw 'Commit changes before reviewing the branch diff.' }
git diff --check "$Base...HEAD"
if ($LASTEXITCODE) { throw 'Resolve the whitespace errors before review.' }
Get-Content .github/prompts/self-review.prompt.md
codex review --base $Base
if ($LASTEXITCODE) { throw 'Review did not complete.' }
