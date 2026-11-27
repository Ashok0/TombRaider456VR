@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\movement-transitions mkdir build\movement-transitions
cl /nologo /std:c++17 /O2 /EHsc /Isrc tools\jump_body_blend_test.cpp /Febuild\movement-transitions\jump-blend.exe /Fobuild\movement-transitions\jump-blend.obj
if errorlevel 1 exit /b 1
build\movement-transitions\jump-blend.exe
if errorlevel 1 exit /b 1
call :production crouch_camera_body_test
if errorlevel 1 exit /b 1
call :production grip_eye_alignment_test
if errorlevel 1 exit /b 1
call :production jump_wall_test
if errorlevel 1 exit /b 1
call :production crouch_transition_test
if errorlevel 1 exit /b 1
call :production upjump_arms_test --jump-only
exit /b %ERRORLEVEL%
:production
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\%1.cpp tools\dynamic_bones_regression.cpp /Febuild\movement-transitions\%1.exe /Fobuild\movement-transitions\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\movement-transitions\%1.exe %2
exit /b %ERRORLEVEL%
