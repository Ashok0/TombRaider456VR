@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\headset-centering-fix /Isrc tools\headset_pivot_tests.cpp /Febuild\headset-centering-fix\checks\previous-build.exe /Fobuild\headset-centering-fix\checks\previous-build.obj
if errorlevel 1 exit /b 2
build\headset-centering-fix\checks\previous-build.exe
if errorlevel 1 exit /b 0
exit /b 3
