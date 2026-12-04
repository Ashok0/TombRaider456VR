@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\turn-glance-transition\baseline build\turn-glance-transition\diagnostic.cpp /Febuild\turn-glance-transition\diagnostic.exe /Fobuild\turn-glance-transition\diagnostic.obj
if errorlevel 1 exit /b 1
build\turn-glance-transition\diagnostic.exe build\turn-glance-transition\session.log
