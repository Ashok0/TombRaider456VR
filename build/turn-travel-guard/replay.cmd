@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\turn-travel-guard\replay.cpp /Febuild\turn-travel-guard\current.exe /Fobuild\turn-travel-guard\current.obj
if errorlevel 1 exit /b 1
build\turn-travel-guard\current.exe build\labelled-roomscale\session.log > build\turn-travel-guard\current.txt
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\labelled-roomscale\baseline\src build\turn-travel-guard\replay.cpp /Febuild\turn-travel-guard\baseline.exe /Fobuild\turn-travel-guard\baseline.obj
if errorlevel 1 exit /b 1
build\turn-travel-guard\baseline.exe build\labelled-roomscale\session.log > build\turn-travel-guard\baseline.txt
