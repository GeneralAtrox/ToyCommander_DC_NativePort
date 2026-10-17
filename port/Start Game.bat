@echo off
rem Toy Commander port: build what changed, then play on game.json's disc image (after Lodoss's Start Game.bat).
rem Extra arguments go to port.exe and win over the saved settings, e.g.  "Start Game.bat" --window 2x
rem The menu bar's choices are kept in build\x86\data\settings.txt; saves and logs are in build\x86\data too.
setlocal
cd /d "%~dp0"
python tools\build.py --engine --jobs 4
if errorlevel 1 (
    echo The build failed; see the messages above.
    pause
    exit /b 1
)
for /f "usebackq delims=" %%d in (`python -c "import json; print(json.load(open('game.json'))['disc'])"`) do set "DISC=%%d"
rem --seconds bounds the run (the watchdog): a day of play.
"build\x86\port.exe" --disc "%DISC%" --seconds 86400 %*
