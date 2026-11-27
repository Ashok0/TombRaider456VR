@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++17 /O2 /EHsc /Ibuild\physical-turn-centering\before /Isrc tools\physical_turn_centering_test.cpp /Febuild\physical-turn-centering\before-test.exe /Fobuild\physical-turn-centering\before-test.obj
if errorlevel 1 exit /b 1
build\physical-turn-centering\before-test.exe