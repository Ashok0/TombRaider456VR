@echo off
rem The intent classifier was retired in favor of headset displacement.
call tools\build_headset_roomscale_tests.cmd %*
exit /b %ERRORLEVEL%
