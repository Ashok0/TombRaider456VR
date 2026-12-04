@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\vr-reference-review\planted_feet_pose_study.cpp /Febuild\vr-reference-review\planted_feet_pose_study.exe /Fobuild\vr-reference-review\planted_feet_pose_study.obj
if errorlevel 1 exit /b 1
build\vr-reference-review\planted_feet_pose_study.exe
