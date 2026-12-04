@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\initial_roomscale_turn_tests.cpp /Febuild\roomscale-turn-stall\initial_roomscale_turn_tests.exe /Fobuild\roomscale-turn-stall\initial_roomscale_turn_tests.obj
if errorlevel 1 exit /b 1
build\roomscale-turn-stall\initial_roomscale_turn_tests.exe
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\turn_pivot_tests.cpp /Febuild\roomscale-turn-stall\turn_pivot_tests.exe /Fobuild\roomscale-turn-stall\turn_pivot_tests.obj
if errorlevel 1 exit /b 1
build\roomscale-turn-stall\turn_pivot_tests.exe
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\roomscale_turn_reacquire_tests.cpp /Febuild\roomscale-turn-stall\reacquire.exe /Fobuild\roomscale-turn-stall\reacquire.obj
if errorlevel 1 exit /b 1
build\roomscale-turn-stall\reacquire.exe tools\roomscale_turn_reacquire_capture.log
exit /b %ERRORLEVEL%
