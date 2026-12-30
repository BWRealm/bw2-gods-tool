$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $true
Set-Location (Split-Path $PSScriptRoot -Parent)

cmake -S . -B build -G "Visual Studio 17 2022" -A Win32
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
New-Item -Force -ItemType Directory dist | Out-Null
Copy-Item build/src/native/Release/Bw2.GodsTool.Native.dll, build/Detours-LICENSE.txt, LICENSE dist/
