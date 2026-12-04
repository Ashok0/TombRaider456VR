@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\sidestep-release-fix\baseline\src build\sidestep-release-fix\trace.cpp /Febuild\sidestep-release-fix\trace.exe /Fobuild\sidestep-release-fix\trace.obj
if errorlevel 1 exit /b 1
build\sidestep-release-fix\trace.exe build\sidestep-release-fix\session.log > build\sidestep-release-fix\trace.txt
