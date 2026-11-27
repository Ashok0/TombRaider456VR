@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\physical-turn-centering mkdir build\physical-turn-centering
for %%T in (physical_turn_centering_test slow_roomscale_tests turn_continuation_tests) do (
 cl /nologo /std:c++17 /O2 /EHsc /Isrc tools\%%T.cpp /Febuild\physical-turn-centering\%%T.exe /Fobuild\physical-turn-centering\%%T.obj
 if errorlevel 1 exit /b 1
 build\physical-turn-centering\%%T.exe
 if errorlevel 1 exit /b 1
)
