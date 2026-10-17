@echo off
rem D7 playtest, in-between frames: full screen at the desktop mode, --present interp, no frame-rate cap, VSync on.
rem Play for a minute or two, then close the game with Alt+F4. Every 5 s the log notes the frames
rem presented per second and the longest gap; the log is copied to handoff\playtest_interp.log for sending back.
rem Compare with "Playtest Tick.bat" (the original frame rate).
setlocal
cd /d "%~dp0"
call "Start Game.bat" --window full --present interp --fps 0 --vsync on
if not exist "..\handoff" mkdir "..\handoff"
copy /y "build\x86\data\logs\port.log" "..\handoff\playtest_interp.log" >nul && echo The log is in handoff\playtest_interp.log
pause
