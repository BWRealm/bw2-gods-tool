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
# Preserve LF for checksum readers that treat CR as part of the filename.
"$hash  $exe`n" | Set-Content "dist/SHA256SUMS.txt" -Encoding ascii -NoNewline

# Run the exact download from an empty directory without a DLL, .config or game.
$smoke = Join-Path $env:TEMP ([Guid]::NewGuid().ToString())
New-Item -ItemType Directory $smoke | Out-Null
try {
    Copy-Item "dist/$exe" $smoke
    $editor = Start-Process -FilePath "$smoke/$exe" -WorkingDirectory $smoke -PassThru
    try {
        # WaitForInputIdle can fire before WinForms creates the main window.
        $deadline = [DateTime]::UtcNow.AddSeconds(20)
        do {
            Start-Sleep -Milliseconds 200
            $editor.Refresh()
            if ($editor.HasExited) { throw "Editor exited during startup ($($editor.ExitCode))." }
            if ($editor.MainWindowTitle -like "*God's Tool*") { break }
            if ([DateTime]::UtcNow -gt $deadline) { throw "Unexpected window '$($editor.MainWindowTitle)'." }
        } while ($true)
        Write-Host "Found $($editor.MainWindowTitle)"
        if (!$editor.CloseMainWindow() -or !$editor.WaitForExit(10000) -or $editor.ExitCode -ne 0) {
            throw 'Editor did not exit cleanly.'
        }
    } finally {
        if (!$editor.HasExited) { $editor.Kill() }
        $editor.Dispose()
    }
    if (@(Get-ChildItem $smoke).Count -ne 1) { throw 'Unexpected files beside the editor.' }
    Write-Host 'Standalone EXE startup and shutdown passed.'
} finally {
    Remove-Item $smoke -Recurse -Force
}
