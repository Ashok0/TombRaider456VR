@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\torso-assisted-reach mkdir build\torso-assisted-reach
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\torso_reach_tests.cpp /Febuild\torso-assisted-reach\torso.exe /Fobuild\torso-assisted-reach\torso.obj
if errorlevel 1 exit /b 1
build\torso-assisted-reach\torso.exe
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\torso_reach_integration_test.cpp tools\dynamic_bones_regression.cpp /Febuild\torso-assisted-reach\production.exe /Fobuild\torso-assisted-reach\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\torso-assisted-reach\production.exe
