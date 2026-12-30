@echo off
REM Package the mod into a .pak using Unreal's UnrealPak.
REM Adjust UE_ROOT and GAME_ROOT to your install paths.

set UE_ROOT=C:\Program Files\Epic Games\UE_5.3
set GAME_ROOT=C:\Program Files (x86)\Steam\steamapps\common\Brick Rigs
set MOD_NAME=BendableBreakableBricks

set UNREALPAK=%UE_ROOT%\Engine\Binaries\Win64\UnrealPak.exe
set STAGE_DIR=%~dp0..\Staged
set OUTPUT=%~dp0..\%MOD_NAME%.pak

if not exist "%STAGE_DIR%" mkdir "%STAGE_DIR%"

REM Copy cooked content into staging (adjust to your cooked output).
xcopy /E /I /Y "%~dp0..\Content" "%STAGE_DIR%\Content"
xcopy /E /I /Y "%~dp0..\Config" "%STAGE_DIR%\Config"

"%UNREALPAK%" "%OUTPUT%" -Create="%STAGE_DIR%" -compress

echo Done: %OUTPUT%
pause
