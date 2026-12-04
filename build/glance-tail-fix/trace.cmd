@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\glance-tail-fix\baseline\src build\glance-tail-fix\trace.cpp /Febuild\glance-tail-fix\trace.exe /Fobuild\glance-tail-fix\trace.obj
if errorlevel 1 exit /b 1
build\glance-tail-fix\trace.exe build\glance-tail-fix\session.log > build\glance-tail-fix\trace.txt
