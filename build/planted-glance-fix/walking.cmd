@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\planted-glance-fix\baseline build\planted-glance-fix\walking.cpp /Febuild\planted-glance-fix\walking.exe /Fobuild\planted-glance-fix\walking.obj
if errorlevel 1 exit /b 1
build\planted-glance-fix\walking.exe build\planted-glance-fix\session.log
