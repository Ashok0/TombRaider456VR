@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++17 /O2 /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Isrc tests\ortho_panel_clip_test.cpp /Febuild\tr2-render-artifacts\clip-456.exe /Fobuild\tr2-render-artifacts\clip-456.obj
if errorlevel 1 exit /b 1
build\tr2-render-artifacts\clip-456.exe
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /O2 /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Ibuild\tr2-render-artifacts\123-work\src tests\ortho_panel_clip_test.cpp /Febuild\tr2-render-artifacts\clip-123.exe /Fobuild\tr2-render-artifacts\clip-123.obj
if errorlevel 1 exit /b 1
build\tr2-render-artifacts\clip-123.exe
