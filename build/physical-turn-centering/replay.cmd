@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++17 /O2 /EHsc /Isrc build\physical-turn-centering\replay.cpp /Febuild\physical-turn-centering\replay.exe /Fobuild\physical-turn-centering\replay.obj
if errorlevel 1 exit /b 1
build\physical-turn-centering\replay.exe "C:\Program Files (x86)\Steam\steamapps\common\Tomb Raider IV-VI Remastered\TombRaiderVR.log"