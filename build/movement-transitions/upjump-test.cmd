@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\upjump_arms_test.cpp tools\dynamic_bones_regression.cpp /Febuild\movement-transitions\upjump_arms_test.exe /Fobuild\movement-transitions\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\movement-transitions\upjump_arms_test.exe
