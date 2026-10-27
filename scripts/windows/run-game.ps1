$ErrorActionPreference = "Stop"

$repoRoot = Resolve-Path (Join-Path $PSScriptRoot "..\..")
$thornfieldDir = Join-Path $repoRoot "thornfield"
$gameExe = Join-Path $thornfieldDir "build\windows\Debug\thornfield.exe"

if (-not (Test-Path $gameExe)) {
    throw "thornfield.exe was not found. Run configure-debug.ps1 and build-debug.ps1 first."
}

Write-Host "=== Thornfield: Game ==="

Push-Location $thornfieldDir
try {
    & $gameExe
}
finally {
    Pop-Location
}
