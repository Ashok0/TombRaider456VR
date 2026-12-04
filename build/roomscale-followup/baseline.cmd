@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\roomscale-followup\before-20261129-081637\456 /Isrc experimental\roomscale\replay.cpp /Febuild\roomscale-followup\baseline.exe /Fobuild\roomscale-followup\baseline.obj
