@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
cd /d "%~dp0.."
if not exist build\shotgun-tests mkdir build\shotgun-tests
cl /nologo /std:c++17 /O2 /EHsc /W3 /DNOMINMAX /Isrc tools\pump_action_tests.cpp /Febuild\shotgun-tests\pump_action_tests.exe /Fobuild\shotgun-tests\ || exit /b 1
build\shotgun-tests\pump_action_tests.exe || exit /b 1
cl /nologo /std:c++17 /O2 /EHsc /W3 /DNOMINMAX /Isrc tools\wrist_twist_tests.cpp /Febuild\shotgun-tests\wrist_twist_tests.exe /Fobuild\shotgun-tests\ || exit /b 1
build\shotgun-tests\wrist_twist_tests.exe || exit /b 1
