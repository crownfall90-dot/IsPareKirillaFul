@echo off
rem Скачанные CC0 материалы коммунлки → импорт в Unreal
title Kommunalka materials
set "UE=D:\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe"
set "PROJ=%~dp0..\IsPareKirillaFul.uproject"
set "PY=%~dp0setup_kommunalka_materials.py"

echo Закрой Unreal Editor, если открыт.
echo.
"%UE%" "%PROJ%" -ExecutePythonScript="%PY%" -unattended -nosplash -log
echo.
echo Готово: /Game/Materials/Kommunalka
pause
