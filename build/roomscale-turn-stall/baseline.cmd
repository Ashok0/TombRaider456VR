@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\roomscale-turn-stall\baseline /Isrc tools\roomscale_turn_reacquire_tests.cpp /Febuild\roomscale-turn-stall\baseline.exe /Fobuild\roomscale-turn-stall\baseline.obj
if errorlevel 1 exit /b 2
build\roomscale-turn-stall\baseline.exe tools\roomscale_turn_reacquire_capture.log
exit /b %ERRORLEVEL%
