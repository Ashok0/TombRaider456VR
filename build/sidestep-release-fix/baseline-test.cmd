@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\sidestep-release-fix\baseline\src tools\inspection_pose_tests.cpp /Febuild\sidestep-release-fix\baseline-test.exe /Fobuild\sidestep-release-fix\baseline-test.obj

if errorlevel 1 exit /b 1
build\sidestep-release-fix\baseline-test.exe tools\inspection_pose_capture.log tools\inspection_pose_steps_capture.log tools\reported_sidestep_pose_capture.log tools\planted_orientation_pose_capture.log
