$ErrorActionPreference = "Stop"

$repoRoot = Resolve-Path (Join-Path $PSScriptRoot "..\..")
$observerDir = Join-Path $repoRoot "thornfield-observer"

if (-not (Get-Command cargo -ErrorAction SilentlyContinue)) {
    throw "Cargo was not found in PATH."
}

Write-Host "=== Thornfield: Observer ==="

Push-Location $observerDir
try {
    cargo run

    if ($LASTEXITCODE -ne 0) {
        throw "Rust Observer exited with an error."
    }
}
finally {
    Pop-Location
}
