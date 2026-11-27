@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d "C:\dev\TombRaider456VR\build\ini-defaults"
cl /nologo /O2 /Gy /std:c++17 /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX verify-123.cpp /Fe:verify-123.exe /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
verify-123.exe "C:\dev\TombRaider456VR\build\ini-defaults\active-123.ini" "C:\dev\TombRaider456VR\build\ini-defaults\first-run-123.ini"
exit /b %ERRORLEVEL%
