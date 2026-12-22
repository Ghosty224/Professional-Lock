#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p ../mods
zig dlltool -m i386:x86-64 -d kernel32.def -l kernel32.lib
zig c++ -target x86_64-windows-gnu -std=c++17 -ffreestanding -O2 -fno-exceptions -fno-rtti -fno-stack-protector -fno-builtin -Wall -Wextra -ISDK/inc -c plugin.cpp -o plugin.obj
zig lld-link /dll /machine:x64 /entry:DllMain /nodefaultlib /dynamicbase /nxcompat /out:../mods/ProfessionalLock.asi /implib:ProfessionalLock.lib plugin.obj kernel32.lib SDK/lib/ViceHook.lib
