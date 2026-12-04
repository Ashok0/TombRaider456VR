@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\sidestep-release-fix\diagnostic /Isrc build\glance-tail-fix\current.cpp /Febuild\sidestep-release-fix\diagnostic.exe /Fobuild\sidestep-release-fix\diagnostic.obj
