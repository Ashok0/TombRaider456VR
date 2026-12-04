@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\planted-glance-fix\baseline build\planted-glance-fix\replay.cpp /Febuild\planted-glance-fix\replay.exe /Fobuild\planted-glance-fix\replay.obj
if errorlevel 1 exit /b 1
build\planted-glance-fix\replay.exe build\planted-glance-fix\session.log
