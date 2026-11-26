@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
call build\crouch-turn123-port\work\tests\build_crouch_transition_tests.cmd
exit /b %ERRORLEVEL%
