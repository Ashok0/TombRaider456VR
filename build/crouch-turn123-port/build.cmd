@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
msbuild build\crouch-turn123-port\work\TombRaiderVR.vcxproj /p:SolutionDir=C:\dev\TombRaider456VR\build\crouch-turn123-port\work\ /p:Configuration=Release /p:Platform=x64 /p:DeployToGame=false /p:TrackFileAccess=false /p:IntDir=C:\dev\TombRaider456VR\build\crouch-turn123-port\obj\ /p:OutDir=C:\dev\TombRaider456VR\build\crouch-turn123-port\bin\ /m /v:minimal /nologo
