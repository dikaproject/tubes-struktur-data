@echo off
cd /d "%~dp0"
cmake -S . -B build
if errorlevel 1 goto gagal
cmake --build build --config Release
if errorlevel 1 goto gagal
build\bin\laundry.exe
goto selesai

:gagal
echo.
echo Build gagal. Pastikan CMake dan compiler (MSVC / MinGW) sudah terpasang.

:selesai
pause
