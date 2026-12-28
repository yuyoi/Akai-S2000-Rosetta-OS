#!/bin/sh
# The Wi-Fi OUT PC test (MSYS2 mingw64). wo.c is the part that goes on the ESP32-S3 unchanged.
cd "$(dirname "$0")"
PATH=/c/msys64/mingw64/bin:$PATH gcc -std=gnu99 -O2 -Wall -o wosim.exe wosim.c wo.c -lws2_32 -lwinmm -lm && echo wosim.exe
