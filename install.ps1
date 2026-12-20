$ErrorActionPreference = "Stop"

$downloadUrl = "https://github.com/uniqoder/tetris/releases/download/v1.0.0/tetris.exe"
$installDir = Join-Path $env:LOCALAPPDATA "Tetris"
$exePath = Join-Path $installDir "tetris.exe"

try {
    Write-Host "`nDownloading Tetris..." -ForegroundColor Cyan

    New-Item -ItemType Directory -Force -Path $installDir | Out-Null
    Invoke-WebRequest -Uri $downloadUrl -OutFile $exePath

    if (!(Test-Path $exePath) -or (Get-Item $exePath).Length -eq 0) {
        throw "Download failed or the executable is empty."
    }

    Write-Host "Starting Tetris...`n" -ForegroundColor Green

    & $exePath

    if ($LASTEXITCODE -ne 0) {
        Write-Host "`nTetris exited with code $LASTEXITCODE" -ForegroundColor Red
    }
}
catch {
    Write-Host "`nError: $_" -ForegroundColor Red
}