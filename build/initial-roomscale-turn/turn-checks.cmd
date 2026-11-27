@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
for %%T in (crouch_turn_tests turn_pivot_tests) do (
 cl /nologo /std:c++17 /O2 /EHsc /Isrc tools\%%T.cpp /Febuild\initial-roomscale-turn\%%T.exe /Fobuild\initial-roomscale-turn\%%T.obj
 if errorlevel 1 exit /b 1
 build\initial-roomscale-turn\%%T.exe
 if errorlevel 1 exit /b 1
)
