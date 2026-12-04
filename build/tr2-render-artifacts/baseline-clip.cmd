@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++17 /O2 /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /DBASELINE /Isrc tests\ortho_panel_clip_test.cpp /Febuild\tr2-render-artifacts\baseline-clip.exe /Fobuild\tr2-render-artifacts\baseline-clip.obj
if errorlevel 1 exit /b 2
build\tr2-render-artifacts\baseline-clip.exe
