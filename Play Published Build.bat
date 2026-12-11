@echo off
rem Compatibility entry point for the local installation.
call "%~dp0Start Game.bat" %*
exit /b %ERRORLEVEL%
