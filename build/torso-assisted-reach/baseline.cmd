@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Ibuild\torso-assisted-reach\baseline\src /Ibuild\torso-assisted-reach\baseline\tools /Ithird_party\openvr\headers build\torso-assisted-reach\baseline\integration.cpp tools\dynamic_bones_regression.cpp /Febuild\torso-assisted-reach\baseline.exe /Fobuild\torso-assisted-reach\baseline\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\torso-assisted-reach\baseline.exe
