@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
for %%T in (turn_pivot_tests slow_roomscale_tests turn_continuation_tests crouch_turn_tests) do (
 cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\%%T.cpp /Febuild\crouch-turn-recovery\%%T.exe /Fobuild\crouch-turn-recovery\%%T.obj
 if errorlevel 1 exit /b 1
 build\crouch-turn-recovery\%%T.exe
 if errorlevel 1 exit /b 1
)
cl /nologo /O2 /std:c++17 /EHsc /Isrc /Itools build\turn-pivot-response\anchor-test.cpp /Febuild\crouch-turn-recovery\anchor.exe /Fobuild\crouch-turn-recovery\anchor.obj
if errorlevel 1 exit /b 1
build\crouch-turn-recovery\anchor.exe
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\lowered_inspection_tests.cpp /Febuild\crouch-turn-recovery\inspection.exe /Fobuild\crouch-turn-recovery\inspection.obj
if errorlevel 1 exit /b 1
build\crouch-turn-recovery\inspection.exe build\glance-turn-entry\stationary-glance.log
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\inspection_turn_tests.cpp /Febuild\crouch-turn-recovery\inspection-turn.exe /Fobuild\crouch-turn-recovery\inspection-turn.obj
if errorlevel 1 exit /b 1
build\crouch-turn-recovery\inspection-turn.exe build\turn-reacquire\session.log
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\opposed_stance_tests.cpp /Febuild\crouch-turn-recovery\opposed.exe /Fobuild\crouch-turn-recovery\opposed.obj
if errorlevel 1 exit /b 1
build\crouch-turn-recovery\opposed.exe build\turn-tracking\session.log
if errorlevel 1 exit /b 1
