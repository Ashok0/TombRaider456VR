@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\glance-tail-fix\runtime mkdir build\glance-tail-fix\runtime
cl /nologo /std:c++17 /Od /Gy /EHsc /DBODY_POSITION_REGRESSION /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\runtime_recenter_body_test.cpp tools\dynamic_bones_regression.cpp /Febuild\glance-tail-fix\runtime\runtime_recenter.exe /Fobuild\glance-tail-fix\runtime\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\glance-tail-fix\runtime\runtime_recenter.exe
exit /b %ERRORLEVEL%
