@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\turn-glance-transition\runtime mkdir build\turn-glance-transition\runtime
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\runtime_recenter_body_test.cpp tools\dynamic_bones_regression.cpp /Febuild\turn-glance-transition\runtime\runtime_recenter.exe /Fobuild\turn-glance-transition\runtime\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\turn-glance-transition\runtime\runtime_recenter.exe
exit /b %ERRORLEVEL%
