@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\held-grip-fire mkdir build\held-grip-fire
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\holster_fire_test.cpp tools\dynamic_bones_regression.cpp /Febuild\held-grip-fire\holster_fire.exe /Fobuild\held-grip-fire\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\held-grip-fire\holster_fire.exe
exit /b %ERRORLEVEL%
