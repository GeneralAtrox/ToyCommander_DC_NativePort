@echo off
rem Toy Commander port: build what changed, then play on game.json's disc image (after Lodoss's Start Game.bat).
rem The build shows its progress (one line counting the files as they compile) and uses every processor; with
rem nothing changed it says "Game is up to date." and starts. The full build output is in build\build.log.
rem "Play.bat" starts the last build at once, with no build step.
rem Extra arguments go to port.exe and win over the saved settings, e.g.  "Start Game.bat" --window 2x
rem The menu bar's choices are kept in build\x86\data\settings.txt; saves and logs are in build\x86\data too.
setlocal
cd /d "%~dp0"
python tools\build.py --engine --progress
if errorlevel 1 (
    echo The build failed; see the messages above.
    pause
    exit /b 1
)
call "%~dp0Play.bat" %*
