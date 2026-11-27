@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc /Ithird_party\openvr\headers tools\first_person_tests.cpp tools\dynamic_bones_regression.cpp build\stick-turn-centering\menu-stub.cpp /Febuild\stick-turn-centering\first_person_tests.exe /Fobuild\stick-turn-centering\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\stick-turn-centering\first_person_tests.exe

