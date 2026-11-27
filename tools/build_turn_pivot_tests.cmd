@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist build\stick-turn-centering mkdir build\stick-turn-centering
cl /nologo /O2 /std:c++17 /EHsc /Isrc tools\turn_pivot_tests.cpp /Febuild\stick-turn-centering\pivot.exe /Fobuild\stick-turn-centering\pivot.obj
if errorlevel 1 exit /b 1
build\stick-turn-centering\pivot.exe
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Itools /Ithird_party\openvr\headers tools\stick_turn_centering_test.cpp tools\dynamic_bones_regression.cpp /Febuild\stick-turn-centering\production.exe /Fobuild\stick-turn-centering\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\stick-turn-centering\production.exe
exit /b %ERRORLEVEL%
