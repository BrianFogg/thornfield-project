$ErrorActionPreference = "Stop"

$repoRoot = Resolve-Path (Join-Path $PSScriptRoot "..\..")
$thornfieldDir = Join-Path $repoRoot "thornfield"

Write-Host "=== Thornfield: Configure Debug (Windows) ==="

Push-Location $thornfieldDir
try {
    cmake --preset windows-debug

    if ($LASTEXITCODE -ne 0) {
        throw "CMake configure failed."
    }

    Write-Host ""
    Write-Host "Configure complete."
}
finally {
    Pop-Location
}
