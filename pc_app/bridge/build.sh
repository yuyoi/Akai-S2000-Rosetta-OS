#!/bin/sh
# Rosetta Panel for PC. Windows: MSYS2 with mingw32 (the XP .exe) and/or mingw64. Linux: g++ (any distro).
#   sh bridge/build.sh          from pc_app/
set -e
cd "$(dirname "$0")"
PANEL=../../hw/colour_screen/firmware/s2000_panel
mkdir -p ../out/gen
cp $PANEL/*.h ../out/gen/                      # the panel code, unchanged ...
cp pc_scsi.h ../out/gen/scsi.h                 # ... but with our scsi.h in place of the ESP one
INC="-I../out/gen -Ishim -I. -I../src"
CXXF="-std=gnu++11 -O2 -Wall -Wno-unused-function -Wno-unused-variable -Wno-unused-but-set-variable -Wno-sign-compare -Wno-narrowing -Wno-misleading-indentation"
if [ "$(uname -s)" = Linux ]; then
  g++ $CXXF $INC rosetta_panel_pc.cpp -x c ../src/scsi_linux.c -x none -o ../out/rosetta_panel -lpthread
  echo "out/rosetta_panel"; exit 0
fi
for T in mingw32:32 mingw64:64; do
  D=/c/msys64/${T%%:*}; [ -x $D/bin/g++ ] || continue
  PATH=$D/bin:$PATH g++ $CXXF $INC -D_WIN32_WINNT=0x0501 -static -s rosetta_panel_pc.cpp -x c ../src/scsi_win.c -x none \
    -o ../out/rosetta_panel_${T##*:}.exe -lws2_32 -lwinmm -Wl,--subsystem,console:$([ ${T##*:} = 32 ] && echo 5.01 || echo 5.02)
  echo "out/rosetta_panel_${T##*:}.exe"
done
