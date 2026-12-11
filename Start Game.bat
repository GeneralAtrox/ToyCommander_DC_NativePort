@echo off
setlocal EnableExtensions DisableDelayedExpansion
rem Use the local installation, or a source build if this is a standalone checkout.
set "TC_HOME=%~dp0..\play\ToyCommander"
if not exist "%TC_HOME%\port.exe" set "TC_HOME=%~dp0port\build\x86"
if not exist "%TC_HOME%\port.exe" (
    echo Toy Commander is not installed. See README.md for build instructions. 1>&2
    exit /b 1
)
if not defined TC_DISC set "TC_DISC=%~dp0Toy Commander\Toy Commander (Europe) (En,Fr,De,Es).cue"
if not exist "%TC_DISC%" (
    echo Retail EU disc image missing. Set TC_DISC to your CUE or GDI file. 1>&2
    exit /b 2
)
if not defined TC_DATA_DIR set "TC_DATA_DIR=%TC_HOME%\data"
"%TC_HOME%\port.exe" --disc "%TC_DISC%" --data-directory "%TC_DATA_DIR%" --seconds 86400 %*
exit /b %ERRORLEVEL%
