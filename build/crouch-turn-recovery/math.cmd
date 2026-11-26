@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\crouch_turn_tests.cpp /Febuild\crouch-turn-recovery\crouch-turn.exe /Fobuild\crouch-turn-recovery\crouch-turn.obj
if errorlevel 1 exit /b 1
build\crouch-turn-recovery\crouch-turn.exe
