$ErrorActionPreference = "Stop"

Write-Host "=== Thornfield: Run Full Stack Hidden ==="

$gameScript = Join-Path $PSScriptRoot "run-game.ps1"
$observerScript = Join-Path $PSScriptRoot "run-observer.ps1"
$aiScript = Join-Path $PSScriptRoot "run-ai.ps1"

$gameProcess = $null
$observerProcess = $null
$aiProcess = $null

function Start-HiddenScript {
    param (
        [string]$ScriptPath
    )

    return Start-Process `
        -FilePath "powershell.exe" `
        -WindowStyle Hidden `
        -PassThru `
        -ArgumentList @(
            "-NoProfile",
            "-ExecutionPolicy", "Bypass",
            "-File", "`"$ScriptPath`""
        )
}

function Stop-ProcessTree {
    param (
        $Process
    )

    if ($null -eq $Process){
        return
    }

    try {
        $Process.Refresh()

        if (!$Process.HasExited){
            taskkill.exe /PID $Process.Id /T /F | Out-Null
        }
    }
    catch {
        # Process already stopped
    }
}

try {
    Write-Host "Starting Thornfield..."
    $gameProcess = Start-HiddenScript $gameScript

    Start-Sleep -Seconds 1

    Write-Host "Starting Observer..."
    $observerProcess = Start-HiddenScript $observerScript

    Start-Sleep -Seconds 1

    Write-Host "Starting AI..."
    $aiProcess = Start-HiddenScript $aiScript

    Write-Host "Thornfield stack launched."
    Write-Host "Close Thornfield to stop the full stack."

    # Thornfield controls the lifetime of the stack.
    $gameProcess.WaitForExit()
}
finally {
    Write-Host "Stopping Thornfield stack..."

    Stop-ProcessTree $aiProcess
    Stop-ProcessTree $observerProcess
    Stop-ProcessTree $gameProcess

    Write-Host "Thornfield stack stopped."
}