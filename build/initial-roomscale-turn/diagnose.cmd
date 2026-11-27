@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++17 /O2 /EHsc /Isrc build\initial-roomscale-turn\diagnose.cpp /Febuild\initial-roomscale-turn\diagnose.exe /Fobuild\initial-roomscale-turn\diagnose.obj
build\initial-roomscale-turn\diagnose.exe build\initial-roomscale-turn\before.log
