@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
set "PIVOT_SOURCE=src"
set "PIVOT_COLLECTION=456"
if "%~1"=="123" (
 set "PIVOT_SOURCE=build\headset-centering-fix\123-work\src"
 set "PIVOT_COLLECTION=123"
)
if not exist build\headset-centering-fix\checks mkdir build\headset-centering-fix\checks
cl /nologo /O2 /std:c++17 /EHsc /I"%PIVOT_SOURCE%" tools\headset_pivot_tests.cpp /Febuild\headset-centering-fix\checks\pivot-%PIVOT_COLLECTION%.exe /Fobuild\headset-centering-fix\checks\pivot-%PIVOT_COLLECTION%.obj
if errorlevel 1 exit /b 1
build\headset-centering-fix\checks\pivot-%PIVOT_COLLECTION%.exe
if errorlevel 1 exit /b 1
cl /nologo /O2 /std:c++17 /EHsc /I"%PIVOT_SOURCE%" tools\headset_roomscale_tests.cpp /Febuild\headset-centering-fix\checks\headset-%PIVOT_COLLECTION%.exe /Fobuild\headset-centering-fix\checks\headset-%PIVOT_COLLECTION%.obj
if errorlevel 1 exit /b 1
build\headset-centering-fix\checks\headset-%PIVOT_COLLECTION%.exe tools\labelled_natural_roomscale_pose_capture.log tools\labelled_roomscale_pose_capture.log tools\inspection_pose_capture.log tools\planted_orientation_pose_capture.log tools\reported_sidestep_pose_capture.log tools\inspection_pose_steps_capture.log tools\post_step_glance_pose_capture.log build\headset-centering-fix\session.log
exit /b %ERRORLEVEL%

