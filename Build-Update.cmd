@echo off
setlocal EnableExtensions DisableDelayedExpansion
cd /d "%~dp0"
title Professional Lock 1.3.1 - Build Update (console)
echo Professional Lock 1.3.1 - Continuous HUD guard
echo Build output is shown directly in this window.
echo No log file will be opened by the launcher.
echo Your existing game installation will not be modified.
echo.
if not exist "%~dp0Source\Build.cmd" goto wrongfolder
if /i "%VSCMD_ARG_TGT_ARCH%"=="x64" goto build
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto missing
set "VSROOT="
for /f "usebackq delims=" %%I in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%I"
if not defined VSROOT goto missing
if not exist "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat" goto missing
echo Preparing Visual Studio x64 environment...
call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 goto failed
:build
echo.
echo Compiling ProfessionalLock.asi...
call "%~dp0Source\Build.cmd"
if errorlevel 1 goto failed
if not exist "%~dp0mods\ProfessionalLock.asi" goto failed
echo.
echo SUCCESS: "%~dp0mods\ProfessionalLock.asi"
echo With GTA VI closed, replace your existing ProfessionalLock.asi.
echo Keep your existing ProfessionalLock.ini.
pause
exit /b 0
:wrongfolder
echo ERROR: Extract this replacement into the existing 1.3.1 update folder.
echo The Source folder must be next to this script.
goto failed
:missing
echo ERROR: Visual Studio x64 C++ build tools not found.
echo Open the x64 Native Tools Command Prompt or install the C++ build tools.
:failed
echo.
echo Build did not complete. Do not install a stale ASI.
echo Please send a screenshot of the full compiler output above.
pause
exit /b 1
