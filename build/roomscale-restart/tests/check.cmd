@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\roomscale-restart\tests\fit_test.cpp /Febuild\roomscale-restart\tests\fit_test.exe /Fobuild\roomscale-restart\tests\fit_test.obj
if errorlevel 1 exit /b 1
build\roomscale-restart\tests\fit_test.exe
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\roomscale-restart\tests\replay.cpp /Febuild\roomscale-restart\tests\replay.exe /Fobuild\roomscale-restart\tests\replay.obj
if errorlevel 1 exit /b 1
build\roomscale-restart\tests\replay.exe tools\labelled_roomscale_pose_capture.log > build\roomscale-restart\tests\labelled.txt
exit /b %ERRORLEVEL%
