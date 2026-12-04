@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc /Itools build\roomscale-turn-stall\negative_debug.cpp /Febuild\roomscale-turn-stall\inspection_heading_tests.exe /Fobuild\roomscale-turn-stall\inspection_heading_tests.obj
if errorlevel 1 exit /b 1
build\roomscale-turn-stall\inspection_heading_tests.exe build\ladder-exit-facing\glance-input.log
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Isrc /Itools build\roomscale-turn-stall\lowered_debug.cpp /Febuild\roomscale-turn-stall\lowered_inspection_tests.exe /Fobuild\roomscale-turn-stall\lowered_inspection_tests.obj
if errorlevel 1 exit /b 1
build\roomscale-turn-stall\lowered_inspection_tests.exe build\glance-turn-entry\stationary-glance.log
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Isrc /Itools tools\inspection_turn_tests.cpp /Febuild\roomscale-turn-stall\inspection_turn_tests.exe /Fobuild\roomscale-turn-stall\inspection_turn_tests.obj
if errorlevel 1 exit /b 1
build\roomscale-turn-stall\inspection_turn_tests.exe build\turn-reacquire\session.log
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Isrc /Itools tools\opposed_stance_tests.cpp /Febuild\roomscale-turn-stall\opposed_stance_tests.exe /Fobuild\roomscale-turn-stall\opposed_stance_tests.obj
if errorlevel 1 exit /b 1
build\roomscale-turn-stall\opposed_stance_tests.exe build\turn-tracking\session.log
if errorlevel 1 exit /b 1

