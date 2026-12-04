@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Isrc /Itools build\roomscale-restart\preservation-tests\physical_turn_centering_test.cpp /Febuild\roomscale-restart\checks\centering-456.exe /Fobuild\roomscale-restart\checks\centering-456.obj
if errorlevel 1 exit /b 1
build\roomscale-restart\checks\centering-456.exe
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\roomscale-restart\123-work\src /IC:\dev\TombRaider123VR\tests build\roomscale-restart\preservation-tests\physical_turn_centering_test.cpp /Febuild\roomscale-restart\checks\centering-123.exe /Fobuild\roomscale-restart\checks\centering-123.obj
if errorlevel 1 exit /b 1
build\roomscale-restart\checks\centering-123.exe
exit /b %ERRORLEVEL%
