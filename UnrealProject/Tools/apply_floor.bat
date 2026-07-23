@echo off
rem Применяет деревянный паркет на UK_Floor (без Fab).
title IsPareKirillaFul - пол
set "UE=D:\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe"
set "PROJ=%~dp0..\IsPareKirillaFul.uproject"
set "PY=%~dp0apply_floor_material.py"

if not exist "%UE%" (
  echo Не найден: %UE%
  pause
  exit /b 1
)

echo Импорт текстур и материал пола...
"%UE%" "%PROJ%" -ExecutePythonScript="%PY%" -unattended -nosplash -log
echo.
echo Готово. Открой L_Main — на UK_Floor должен быть паркет.
pause
