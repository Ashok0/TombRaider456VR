@echo off
rem Run the current geometric-pivot and translation regression suites.
call tools\build_headset_pivot_tests.cmd %*
exit /b %ERRORLEVEL%
