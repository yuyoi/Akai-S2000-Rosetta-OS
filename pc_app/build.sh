#!/bin/sh
# Rosetta PC: one .exe, no installer. 32-bit (runs on XP SP2/SP3 .. Windows 11, and has ASPI) when the
# i686 compiler is there (MSYS2: pacman -S mingw-w64-i686-gcc), else a 64-bit one for Vista .. 11.
cd "$(dirname "$0")"
mkdir -p out
for tc in /c/msys64/mingw32 /c/msys64/mingw64; do
  [ -x "$tc/bin/gcc.exe" ] || continue
  bits=$([ "$tc" = /c/msys64/mingw32 ] && echo 32 || echo 64)
  sub=$([ $bits = 32 ] && echo 5.01 || echo 5.02)
  PATH="$tc/bin:$PATH" gcc -std=c99 -O2 -Wall -Wno-unused-function -D_WIN32_WINNT=0x0501 -DWINVER=0x0501 \
    -mwindows -static -Wl,--subsystem,windows:$sub -Wl,--major-os-version,5 -Wl,--minor-os-version,1 \
    -o out/rosetta_pc_$bits.exe src/rosetta_pc.c src/scsi_win.c -lws2_32 -lwinmm -lcomdlg32 -lshell32 || exit 1
  echo "out/rosetta_pc_$bits.exe"
done
