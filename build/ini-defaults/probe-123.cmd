@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d "C:\dev\TombRaider456VR\build\ini-defaults"
cl /nologo /O2 /Gy /std:c++17 /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX probe-123.cpp /Fe:probe-123.exe /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
probe-123.exe "C:\dev\TombRaider456VR\build\ini-defaults\active-123.ini" > fallback-diff-123.txt
exit /b %ERRORLEVEL%
