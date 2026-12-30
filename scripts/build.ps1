#Requires -Version 7.3
$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $true
Set-Location (Split-Path $PSScriptRoot -Parent)

cmake -S . -B build -G "Visual Studio 17 2022" -A Win32
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
dotnet build tests/managed -c Release
New-Item -Force -ItemType Directory build/previews,dist | Out-Null
& ./tests/managed/bin/Release/net48/Bw2.GodsTool.Tests.exe --workers=1 --work=build/previews --noresult
if ($LASTEXITCODE) { throw "Managed tests failed." }

$version = (Get-Content VERSION -Raw).Trim()
$exe = "bw2-gods-tool-$version-win-x86.exe"
Copy-Item src/editor/bin/Release/net48/Bw2.GodsTool.exe "dist/$exe"
$hash = (Get-FileHash "dist/$exe" -Algorithm SHA256).Hash.ToLowerInvariant()
"$hash  $exe" | Set-Content "dist/SHA256SUMS.txt" -Encoding ascii
