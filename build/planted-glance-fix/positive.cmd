@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc /Itools build\planted-glance-fix\positive.cpp /Febuild\planted-glance-fix\positive.exe /Fobuild\planted-glance-fix\positive.obj
if errorlevel 1 exit /b 1
build\planted-glance-fix\positive.exe
