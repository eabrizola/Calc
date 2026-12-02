@echo off
rem Compila a calculadora visual em C (precisa do gcc/MinGW no PATH).
cd /d "%~dp0"
windres recursos.rc -O coff -o recursos.o || exit /b 1
gcc -Wall -Wextra -O2 calculadora_visual.c recursos.o -o calculadora_visual.exe -mwindows -municode -lgdi32 || exit /b 1
del recursos.o
echo Pronto: calculadora_visual.exe
