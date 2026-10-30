@echo off
setlocal EnableExtensions DisableDelayedExpansion
rem Toy Commander native port: build this laptop's own copy, then play (after Lodoss's Start Game.bat).
rem Builds only what changed (every processor, its progress shown), then starts the game on game.json's disc image.
rem "Play.bat" starts the last build at once, with no build step.
rem Extra arguments go to port.exe and win over the saved settings, e.g.  "Start Game.bat" --window full
rem Settings, saves and logs are in port\build\x86\data.
call "%~dp0port\Start Game.bat" %*
set "TC_EXIT=%ERRORLEVEL%"
if not "%TC_EXIT%"=="0" (
    echo.
    echo Toy Commander exited with error code %TC_EXIT%.
    pause
)
exit /b %TC_EXIT%
