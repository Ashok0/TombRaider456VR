@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /DTRANSITION_BASELINE /Ibuild\turn-glance-transition\baseline tools\turn_glance_transition_tests.cpp /Febuild\turn-glance-transition\baseline-test.exe /Fobuild\turn-glance-transition\baseline-test.obj
