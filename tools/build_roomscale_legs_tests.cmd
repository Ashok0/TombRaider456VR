@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\roomscale-legs mkdir build\roomscale-legs
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\roomscale_legs_test.cpp tools\dynamic_bones_regression.cpp /Febuild\roomscale-legs\roomscale_legs.exe /Fobuild\roomscale-legs\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\roomscale-legs\roomscale_legs.exe
exit /b %ERRORLEVEL%
