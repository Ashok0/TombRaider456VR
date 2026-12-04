@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /DPLANTED_TRAVEL_BASELINE /EHsc /Ibuild\planted-glance-fix\baseline tools\planted_glance_travel_tests.cpp /Febuild\planted-glance-fix\baseline-test.exe /Fobuild\planted-glance-fix\baseline-test.obj
if errorlevel 1 exit /b 1
build\planted-glance-fix\baseline-test.exe tools\planted_glance_travel_capture.log
