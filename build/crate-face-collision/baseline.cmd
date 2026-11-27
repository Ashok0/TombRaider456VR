@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers build\crate-face-collision\baseline_test.cpp tools\dynamic_bones_regression.cpp /Febuild\crate-face-collision\baseline.exe /Fobuild\crate-face-collision\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 2
build\crate-face-collision\baseline.exe
exit /b %ERRORLEVEL%
