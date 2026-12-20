$ErrorActionPreference = "Stop"

$downloadUrl = "https://github.com/uniqoder/tetris/releases/download/v1.0.0/tetris.exe"
$installDir = Join-Path $env:LOCALAPPDATA "Tetris"
$exePath = Join-Path $installDir "tetris.exe"

Write-Host "Downloading Tetris..." -ForegroundColor Cyan

New-Item -ItemType Directory -Force -Path $installDir | Out-Null
Invoke-WebRequest -Uri $downloadUrl -OutFile $exePath

Write-Host "Launching Tetris..." -ForegroundColor Green

Start-Process -FilePath $exePath -Wait