@echo off
setlocal
cd /d "%~dp0.."
if not exist Saved\Tests mkdir Saved\Tests
set "TEMP=%CD%\Saved\Tests"
set "TMP=%TEMP%"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" -vcvars_ver=14.50 >nul
cl /nologo /std:c++20 /W4 /EHsc Tests\Rules.cpp /FoSaved\Tests\Rules.obj /FeSaved\Tests\Rules.exe && Saved\Tests\Rules.exe
