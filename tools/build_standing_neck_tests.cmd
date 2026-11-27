@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\standing-neck mkdir build\standing-neck
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\standing_neck_clearance_tests.cpp /Febuild\standing-neck\clearance.exe /Fobuild\standing-neck\clearance.obj
if errorlevel 1 exit /b 1
build\standing-neck\clearance.exe
exit /b %ERRORLEVEL%
