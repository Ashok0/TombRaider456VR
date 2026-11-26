@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\crouch-turn123-port\work\src build\crouch-turn123-port\work\tests\crouch_turn_tests.cpp /Febuild\crouch-turn123-port\crouch-turn.exe /Fobuild\crouch-turn123-port\crouch-turn.obj
if errorlevel 1 exit /b 1
build\crouch-turn123-port\crouch-turn.exe
if errorlevel 1 exit /b 1
call build\crouch-turn123-port\work\tests\build_crouch_transition_tests.cmd
if errorlevel 1 exit /b 1
call build\crouch-turn123-port\work\tests\build_locomotion_selftest.cmd
exit /b %ERRORLEVEL%
