@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /std:c++17 /EHsc /Ibuild\roomscale-sequence-review\candidate-src /Isrc experimental\roomscale\replay.cpp /Febuild\roomscale-sequence-review\candidate.exe /Fobuild\roomscale-sequence-review\candidate.obj
if errorlevel 1 exit /b 1
python experimental\roomscale\check_recordings.py build\roomscale-sequence-review\candidate.exe build\roomscale-sequence-review\candidate-acceptance.json
