@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\runtime-recenter-body mkdir build\runtime-recenter-body
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\runtime_recenter_body_test.cpp tools\dynamic_bones_regression.cpp /Febuild\runtime-recenter-body\runtime_recenter.exe /Fobuild\runtime-recenter-body\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\runtime-recenter-body\runtime_recenter.exe
exit /b %ERRORLEVEL%
