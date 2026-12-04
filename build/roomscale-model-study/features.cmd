@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\roomscale-sequence-review\candidate-src /Isrc build\roomscale-model-study\features.cpp /Febuild\roomscale-model-study\features.exe /Fobuild\roomscale-model-study\features.obj
