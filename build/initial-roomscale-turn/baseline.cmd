@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++17 /O2 /EHsc /Ibuild\initial-roomscale-turn\baseline /Isrc tools\initial_roomscale_turn_tests.cpp /Febuild\initial-roomscale-turn\baseline.exe /Fobuild\initial-roomscale-turn\baseline.obj
if errorlevel 1 exit /b 2
build\initial-roomscale-turn\baseline.exe
