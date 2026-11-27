@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\latest-123-port\work\src build\latest-123-port\work\tests\torso_reach_tests.cpp /Febuild\latest-123-port\torso.exe /Fobuild\latest-123-port\torso.obj
if errorlevel 1 exit /b 1
build\latest-123-port\torso.exe
if errorlevel 1 exit /b 1
call build\latest-123-port\work\tests\build_locomotion_selftest.cmd
exit /b %ERRORLEVEL%
