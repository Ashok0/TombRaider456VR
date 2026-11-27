@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /Od /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Ibuild\latest-123-port\work\src /Ibuild\latest-123-port\work\third_party\openvr\headers build\latest-123-port\work\tests\locomotion_selftest.cpp build\latest-123-port\work\src\InlineHook.cpp build\latest-123-port\work\src\Log.cpp /Febuild\latest-123-port\full-debug.exe /Fobuild\latest-123-port\ /link /OPT:REF user32.lib
if errorlevel 1 exit /b 1
build\latest-123-port\full-debug.exe
