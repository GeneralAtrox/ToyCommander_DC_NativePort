@echo off
rem Toy Commander port: play the last build at once, with no build step ("Start Game.bat" updates it first).
rem Extra arguments go to port.exe and win over the saved settings, e.g.  Play.bat --window full
setlocal
cd /d "%~dp0"
if not exist "build\x86\port.exe" (
    echo The game is not built yet: run "Start Game.bat" once.
    pause
    exit /b 1
)
for /f "usebackq delims=" %%d in (`python -c "import json; print(json.load(open('game.json'))['disc'])"`) do set "DISC=%%d"
rem --seconds bounds the run (the watchdog): a day of play.
"build\x86\port.exe" --disc "%DISC%" --seconds 86400 %*
