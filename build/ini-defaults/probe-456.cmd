@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d "C:\dev\TombRaider456VR\build\ini-defaults"
cl /nologo /O2 /Gy /std:c++17 /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX probe-456.cpp /Fe:probe-456.exe /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
probe-456.exe "C:\dev\TombRaider456VR\build\ini-defaults\active-456.ini" > fallback-diff-456.txt
exit /b %ERRORLEVEL%
