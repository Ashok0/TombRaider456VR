@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d %~dp0
cl /nologo /std:c++17 /O1 /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /I..\..\src ..\..\tools\vr_menu_tests.cpp ..\..\src\Log.cpp /Fe:vr_menu_tests.exe user32.lib kernel32.lib >build.log 2>&1
if errorlevel 1 (type build.log & exit /b 1)
vr_menu_tests.exe
