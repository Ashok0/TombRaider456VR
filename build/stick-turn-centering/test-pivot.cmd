@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\turn_pivot_tests.cpp /Febuild\stick-turn-centering\pivot.exe /Fobuild\stick-turn-centering\pivot.obj
if errorlevel 1 exit /b 1
build\stick-turn-centering\pivot.exe
