@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /DINSPECTION_POSE_BASELINE /Ibuild\glance-tail-fix\baseline\src tools\inspection_pose_tests.cpp /Febuild\glance-tail-fix\baseline.exe /Fobuild\glance-tail-fix\baseline.obj
if errorlevel 1 exit /b 2
build\glance-tail-fix\baseline.exe tools\inspection_pose_capture.log tools\inspection_pose_steps_capture.log
exit /b %ERRORLEVEL%
