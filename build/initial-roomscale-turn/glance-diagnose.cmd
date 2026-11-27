@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build/initial-roomscale-turn/glance-diagnose.cpp /Febuild/initial-roomscale-turn/glance-diagnose.exe /Fobuild/initial-roomscale-turn/glance-diagnose.obj
if errorlevel 1 exit /b 1
build\initial-roomscale-turn\glance-diagnose.exe build\glance-turn-entry\stationary-glance.log
