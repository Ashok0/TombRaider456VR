@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\roomscale-restart\tests\diagnose.cpp /Febuild\roomscale-restart\tests\diagnose.exe /Fobuild\roomscale-restart\tests\diagnose.obj
if errorlevel 1 exit /b 1
build\roomscale-restart\tests\diagnose.exe tools\labelled_roomscale_pose_capture.log > build\roomscale-restart\tests\diagnose.txt
