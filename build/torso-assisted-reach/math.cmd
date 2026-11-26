@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\torso_reach_tests.cpp /Febuild\torso-assisted-reach\torso.exe /Fobuild\torso-assisted-reach\torso.obj
if errorlevel 1 exit /b 1
build\torso-assisted-reach\torso.exe
