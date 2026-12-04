@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\controller-travel-review\walk.cpp /Febuild\controller-travel-review\walk.exe /Fobuild\controller-travel-review\walk.obj
build\controller-travel-review\walk.exe
