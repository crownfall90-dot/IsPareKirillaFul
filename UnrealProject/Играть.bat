@echo off
rem ====== Запуск игры «Дядя Кирилл» (UE 5.8) ======
rem Двойной клик по этому файлу запускает игру в окне 1920x1080.
title Дядя Кирилл - запуск...
set "UE=D:\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe"
set "PROJ=%~dp0IsPareKirillaFul.uproject"

if not exist "%UE%" (
  echo Не найден UnrealEditor: %UE%
  echo Проверь путь к движку UE 5.8.
  pause
  exit /b 1
)

start "" "%UE%" "%PROJ%" /Game/Maps/L_Main -game -windowed -resx=1920 -resy=1080
exit /b 0
