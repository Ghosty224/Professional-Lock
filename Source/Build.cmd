@echo off
setlocal
cd /d "%~dp0"
if not exist "..\mods" mkdir "..\mods"
cl /nologo /std:c++17 /EHsc /O2 /MT /LD /W4 /I SDK\inc plugin.cpp SDK\lib\ViceHook.lib kernel32.lib /link /MACHINE:X64 /OUT:..\mods\ProfessionalLock.asi /IMPLIB:ProfessionalLock.lib
exit /b %errorlevel%
