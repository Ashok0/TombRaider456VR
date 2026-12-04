@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Isrc build\controller-travel-review\probe.cpp /Febuild\controller-travel-review\probe.exe /Fobuild\controller-travel-review\probe.obj
if errorlevel 1 exit /b 1
build\controller-travel-review\probe.exe build\controller-travel-review\session.log tools\planted_glance_travel_capture.log tools\turn_glance_transition_capture.log
