@echo off
rem D7 playtest, the reference: full screen at the desktop mode, --present tick (one frame per game frame, as the
rem console), VSync on. Play the same stretch as with "Playtest Interp.bat", then close the game with Alt+F4; the log is copied to
rem handoff\playtest_tick.log for sending back.
setlocal
cd /d "%~dp0"
call "Start Game.bat" --window full --present tick --vsync on
if not exist "..\handoff" mkdir "..\handoff"
copy /y "build\x86\data\logs\port.log" "..\handoff\playtest_tick.log" >nul && echo The log is in handoff\playtest_tick.log
pause
