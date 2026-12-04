@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /D_CRT_SECURE_NO_WARNINGS /Isrc build\roomscale-turn-90\replay.cpp /Febuild\roomscale-turn-90\replay.exe /Fobuild\roomscale-turn-90\replay.obj
if errorlevel 1 exit /b 1
build\roomscale-turn-90\replay.exe build\roomscale-turn-90\session.log > build\roomscale-turn-90\replay.log
exit /b %ERRORLEVEL%

