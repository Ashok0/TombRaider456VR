@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\roomscale-sequence-review\diagnose.cpp /Febuild\roomscale-sequence-review\diagnose.exe /Fobuild\roomscale-sequence-review\diagnose.obj
