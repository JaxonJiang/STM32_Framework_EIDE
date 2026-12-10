@echo off
setlocal
if /I "%~1"=="--preview" (
    powershell.exe -NoLogo -NoProfile -ExecutionPolicy Bypass -File "%~dp0clean_project.ps1" -WhatIf
) else (
    powershell.exe -NoLogo -NoProfile -ExecutionPolicy Bypass -File "%~dp0clean_project.ps1"
)
set "clean_exit_code=%ERRORLEVEL%"
if not "%clean_exit_code%"=="0" echo Cleanup failed. See the error above.
pause
exit /b %clean_exit_code%
