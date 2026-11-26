@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\climbing-reach mkdir build\climbing-reach
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\climbing_reach_test.cpp tools\dynamic_bones_regression.cpp /Febuild\climbing-reach\climbing.exe /Fobuild\climbing-reach\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\climbing-reach\climbing.exe
