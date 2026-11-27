@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\crate-face-collision mkdir build\crate-face-collision
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\crate_face_collision_test.cpp tools\dynamic_bones_regression.cpp /Febuild\crate-face-collision\faces.exe /Fobuild\crate-face-collision\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\crate-face-collision\faces.exe
exit /b %ERRORLEVEL%
