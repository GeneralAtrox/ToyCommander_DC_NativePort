@echo off
setlocal EnableExtensions DisableDelayedExpansion
rem Toy Commander native port: the quick route: play at once, with nothing built here. It first asks laptop2 (about a second)
rem for a build newer than the one in ..\play\ToyCommander and copies it over when there is one (the build before stays in
rem ..\play\ToyCommander\previous), then starts the game. Saves and settings are in ..\play\ToyCommander\data, the log is ..\play\ToyCommander\data\logs\port.log.
rem With laptop2 off it plays the build it has. The shared script is ..\play\launch.py.
rem "Start Game.bat" instead builds laptop2's newest source, which may crash. "Build and Play (this laptop).bat" builds
rem this laptop's own copy of the repository instead, which takes minutes.
rem Extra arguments go to port.exe, e.g.  "Play Published Build.bat" --window full
python "%~dp0..\play\launch.py" ToyCommander "%~dp0Toy Commander\Toy Commander (Europe) (En,Fr,De,Es).cue" %*
set "RC=%ERRORLEVEL%"
if "%RC%"=="90" (
    echo Building this laptop's copy instead...
    call "%~dp0Build and Play (this laptop).bat" %*
    exit /b
)
if not "%RC%"=="0" (
    echo.
    echo Toy Commander exited with error code %RC%. The log is play\ToyCommander\data\logs\port.log.
    pause
)
exit /b %RC%
