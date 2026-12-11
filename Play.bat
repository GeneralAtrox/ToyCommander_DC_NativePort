@echo off
setlocal EnableExtensions DisableDelayedExpansion
rem Toy Commander native port: double-click to play the last build at once, with no build step.
rem "Build and Play (this laptop).bat" updates this source build. Extra arguments go to port.exe, e.g.  Play.bat --window full
call "%~dp0port\Play.bat" %*
set "TC_EXIT=%ERRORLEVEL%"
if not "%TC_EXIT%"=="0" (
    echo.
    echo Toy Commander exited with error code %TC_EXIT%.
    pause
)
exit /b %TC_EXIT%
