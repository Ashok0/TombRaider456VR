@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\turn-glance-transition\corrected.cpp /Febuild\turn-glance-transition\corrected.exe /Fobuild\turn-glance-transition\corrected.obj
if errorlevel 1 exit /b 1
build\turn-glance-transition\corrected.exe build\turn-glance-transition\session.log
