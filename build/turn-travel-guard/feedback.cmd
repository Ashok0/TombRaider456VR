@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\turn-travel-guard\feedback.cpp /Febuild\turn-travel-guard\current-feedback.exe /Fobuild\turn-travel-guard\current-feedback.obj
if errorlevel 1 exit /b 1
build\turn-travel-guard\current-feedback.exe build\labelled-roomscale\session.log > build\turn-travel-guard\current-feedback.txt
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\labelled-roomscale\baseline\src build\turn-travel-guard\feedback.cpp /Febuild\turn-travel-guard\baseline-feedback.exe /Fobuild\turn-travel-guard\baseline-feedback.obj
if errorlevel 1 exit /b 1
build\turn-travel-guard\baseline-feedback.exe build\labelled-roomscale\session.log > build\turn-travel-guard\baseline-feedback.txt
