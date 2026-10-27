$ErrorActionPreference = "Stop"

$repoRoot = Resolve-Path (Join-Path $PSScriptRoot "..\..")

$configureScript = Join-Path $PSScriptRoot "configure-debug.ps1"
$buildScript = Join-Path $PSScriptRoot "build-debug.ps1"
$gameScript = Join-Path $PSScriptRoot "run-game.ps1"
$observerScript = Join-Path $PSScriptRoot "run-observer.ps1"
$aiScript = Join-Path $PSScriptRoot "run-ai.ps1"

$aiEntryPoint = Join-Path $repoRoot "thornfield-ai\main.py"

Write-Host "=== Thornfield: Configure ==="
& $configureScript

Write-Host ""
Write-Host "=== Thornfield: Build ==="
& $buildScript

Write-Host ""
Write-Host "=== Thornfield: Starting Observer ==="
Start-Process powershell.exe -ArgumentList @(
    "-NoExit",
    "-ExecutionPolicy", "Bypass",
    "-File", "`"$observerScript`""
)

Start-Sleep -Seconds 1

Write-Host "=== Thornfield: Starting Game ==="
Start-Process powershell.exe -ArgumentList @(
    "-NoExit",
    "-ExecutionPolicy", "Bypass",
    "-File", "`"$gameScript`""
)

if (Test-Path $aiEntryPoint) {
    Write-Host "=== Thornfield: Starting AI ==="
    Start-Process powershell.exe -ArgumentList @(
        "-NoExit",
        "-ExecutionPolicy", "Bypass",
        "-File", "`"$aiScript`""
    )
}
else {
    Write-Host ""
    Write-Host "AI not started because thornfield-ai\main.py does not exist yet."
}
