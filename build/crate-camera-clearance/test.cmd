@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\jump_wall_test.cpp tools\dynamic_bones_regression.cpp /Febuild\crate-camera-clearance\jump_wall.exe /Fobuild\crate-camera-clearance\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\crate-camera-clearance\jump_wall.exe
