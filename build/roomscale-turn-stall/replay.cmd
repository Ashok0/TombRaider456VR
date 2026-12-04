@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /D_CRT_SECURE_NO_WARNINGS /IC:\dev\TombRaider123VR\src build\roomscale-turn-stall\replay.cpp /Febuild\roomscale-turn-stall\replay.exe /Fobuild\roomscale-turn-stall\replay.obj
if errorlevel 1 exit /b 1
build\roomscale-turn-stall\replay.exe build\roomscale-turn-stall\session.log > build\roomscale-turn-stall\replay.log
exit /b %ERRORLEVEL%
