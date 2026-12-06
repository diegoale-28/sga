@echo off
REM Compila SGA con MinGW-w64 (gcc debe estar en el PATH)
setlocal

where gcc >nul 2>nul
if errorlevel 1 (
    echo No se encontro gcc en el PATH.
    echo Instala MSYS2 y agrega C:\msys64\ucrt64\bin al PATH.
    pause
    exit /b 1
)

if not exist recursos\icono.res (
    windres -I recursos recursos\icono.rc -O coff -o recursos\icono.res
)

gcc -std=c11 -Wall -Wextra -O2 main.c recursos\icono.res -o SGA.exe -static
if errorlevel 1 (
    echo.
    echo La compilacion fallo.
    pause
    exit /b 1
)

echo.
echo Listo: SGA.exe
pause
