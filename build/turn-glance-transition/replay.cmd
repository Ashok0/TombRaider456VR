@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\turn-glance-transition\replay.cpp /Febuild\turn-glance-transition\replay.exe /Fobuild\turn-glance-transition\replay.obj
if errorlevel 1 exit /b 1
build\turn-glance-transition\replay.exe build\turn-glance-transition\session.log
