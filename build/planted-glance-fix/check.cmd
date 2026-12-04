@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\planted-glance-fix\check.cpp /Febuild\planted-glance-fix\check.exe /Fobuild\planted-glance-fix\check.obj
if errorlevel 1 exit /b 1
build\planted-glance-fix\check.exe build\planted-glance-fix\session.log
