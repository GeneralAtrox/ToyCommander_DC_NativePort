@echo off
rem Starts the Toy Commander decompile server and opens its monitor page.
rem Close this window (or press Ctrl+C) to stop the server.
title Toy Commander decomp server (port 8765)

netstat -ano | findstr /R /C:":8765 .*LISTENING" >nul
if %errorlevel%==0 (
    echo The server is already running. Opening the monitor page.
    start "" http://localhost:8765
    timeout /t 3 >nul
    exit /b 0
)

start "" cmd /c "timeout /t 4 >nul & start http://localhost:8765"
if "%DECOMP_PIPELINE%"=="" set "DECOMP_PIPELINE=C:\Projects\DecompPipeline"
python "%DECOMP_PIPELINE%\decomp.py" --project "%~dp0decomp" serve
echo.
echo Server stopped.
pause
