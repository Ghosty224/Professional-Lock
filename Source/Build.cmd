@echo off
setlocal
cd /d "%~dp0"
where cl.exe >nul 2>&1
if errorlevel 1 (
    echo ERROR: x64 Visual Studio C++ compiler not on PATH.
    exit /b 1
)
if not exist "..\mods" mkdir "..\mods"
if exist "ProfessionalLock.new.asi" del /q "ProfessionalLock.new.asi"
cl /nologo /std:c++17 /EHsc /O2 /MT /LD /W4 /I SDK\inc plugin.cpp SDK\lib\ViceHook.lib kernel32.lib /link /MACHINE:X64 /OUT:ProfessionalLock.new.asi /IMPLIB:ProfessionalLock.lib
if errorlevel 1 exit /b 1
if not exist "ProfessionalLock.new.asi" exit /b 1
move /y "ProfessionalLock.new.asi" "..\mods\ProfessionalLock.asi" >nul
if errorlevel 1 exit /b 1
exit /b 0
