@echo off
rem Compila a calculadora visual em C++ (precisa do g++/MinGW no PATH).
cd /d "%~dp0"
windres recursos.rc -O coff -o recursos.o || exit /b 1
g++ -std=c++17 -Wall -Wextra -O2 calculadora_visual.cpp recursos.o -o calculadora_visual.exe -mwindows -municode -lgdi32 || exit /b 1
del recursos.o
echo Pronto: calculadora_visual.exe
