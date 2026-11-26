@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\traversal_ik_test.cpp /Febuild\climbing-reach\traversal.exe /Fobuild\climbing-reach\traversal.obj
if errorlevel 1 exit /b 1
build\climbing-reach\traversal.exe
