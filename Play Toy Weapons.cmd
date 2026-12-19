@echo off
setlocal
cd /d "%~dp0"
if not exist Binaries\Win64\UnrealEditor-ToyWeapons.dll (
    powershell.exe -NoProfile -File Tools\Build.ps1
    if errorlevel 1 goto failed
)
powershell.exe -NoProfile -File Tools\Play.ps1
if not errorlevel 1 exit /b 0
:failed
echo See Saved\Play\Game.log and Saved\Build\Build.txt for details.
pause
exit /b 1
