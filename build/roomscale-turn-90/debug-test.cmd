@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /D_CRT_SECURE_NO_WARNINGS /Isrc build\roomscale-turn-90\debug-test.cpp /Febuild\roomscale-turn-90\debug-test.exe /Fobuild\roomscale-turn-90\debug-test.obj
if errorlevel 1 exit /b 1
build\roomscale-turn-90\debug-test.exe build\roomscale-turn-90\../../tools/rising_roomscale_turn_capture.log > build\roomscale-turn-90\debug-test.log
exit /b %ERRORLEVEL%

