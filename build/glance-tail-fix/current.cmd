@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\glance-tail-fix\current.cpp /Febuild\glance-tail-fix\current.exe /Fobuild\glance-tail-fix\current.obj
if errorlevel 1 exit /b 1
build\glance-tail-fix\current.exe build\glance-tail-fix\session.log > build\glance-tail-fix\current.txt
