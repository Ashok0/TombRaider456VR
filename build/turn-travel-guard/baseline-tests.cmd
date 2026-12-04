@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\labelled-roomscale\baseline\src tools\inspection_pose_tests.cpp /Febuild\turn-travel-guard\baseline-tests.exe /Fobuild\turn-travel-guard\baseline-tests.obj
if errorlevel 1 exit /b 1
build\turn-travel-guard\baseline-tests.exe tools\inspection_pose_capture.log tools\inspection_pose_steps_capture.log tools\reported_sidestep_pose_capture.log tools\planted_orientation_pose_capture.log tools\labelled_roomscale_pose_capture.log
exit /b %ERRORLEVEL%
