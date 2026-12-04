@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\controller-travel-review\compare.cpp /Febuild\controller-travel-review\compare.exe /Fobuild\controller-travel-review\compare.obj
if errorlevel 1 exit /b 1
build\controller-travel-review\compare.exe build\controller-travel-review\session.log > build\controller-travel-review\current.txt
cl /nologo /O2 /std:c++17 /EHsc /DBASELINE /Ibuild\controller-travel-review\baseline\src /Isrc build\controller-travel-review\compare.cpp /Febuild\controller-travel-review\compare-old.exe /Fobuild\controller-travel-review\compare-old.obj
if errorlevel 1 exit /b 1
build\controller-travel-review\compare-old.exe build\controller-travel-review\session.log > build\controller-travel-review\old.txt
