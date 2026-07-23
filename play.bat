@echo off
cd /d "%~dp0"

set "EXE=%~dp0UnrealProject\Packaged\Win64\UncleKirill.exe"
set "DIR=%~dp0UnrealProject\Packaged\Win64"
set "UPROJECT=%~dp0UnrealProject\IsPareKirillaFul.uproject"
set "UE=D:\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe"

echo.
echo  IsPareKirillaFul - launch
echo.

taskkill /IM UncleKirill.exe /F >nul 2>&1
timeout /t 1 /nobreak >nul

if /I "%~1"=="editor" goto editor
if /I "%~1"=="game" goto game_editor

if not exist "%EXE%" (
  echo  [WARN] Packaged exe not found: %EXE%
  echo  Falling back to editor -game...
  goto game_editor
)

echo  Starting %EXE%
start "" /D "%DIR%" "%EXE%" -fullscreen
exit /b 0

:game_editor
if not exist "%UE%" (
  echo  [ERROR] UE not found: %UE%
  pause
  exit /b 1
)
if not exist "%UPROJECT%" (
  echo  [ERROR] Missing: %UPROJECT%
  pause
  exit /b 1
)
echo  Starting Unreal -game
start "" "%UE%" "%UPROJECT%" -game
exit /b 0

:editor
if not exist "%UE%" (
  echo  [ERROR] UE not found: %UE%
  pause
  exit /b 1
)
echo  Starting Unreal Editor
start "" "%UE%" "%UPROJECT%"
exit /b 0
