@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\headset-roomscale\runtime mkdir build\headset-roomscale\runtime
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\headset_roomscale_runtime_test.cpp tools\dynamic_bones_regression.cpp /Febuild\headset-roomscale\runtime\headset_runtime.exe /Fobuild\headset-roomscale\runtime\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\headset-roomscale\runtime\headset_runtime.exe
exit /b %ERRORLEVEL%
