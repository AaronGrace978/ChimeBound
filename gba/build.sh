#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p out
if [ -d /tmp/arm/usr ]; then
 export PATH=/tmp/arm/usr/bin:/tmp/arm/usr/lib/llvm-19/bin:$PATH
 export LD_LIBRARY_PATH=/tmp/arm/usr/lib/x86_64-linux-gnu:${LD_LIBRARY_PATH:-}
fi
if [ ! -f out/gfx.c ] || [ tools/compile.mjs -nt out/gfx.c ] || [ "${1:-}" = art ]; then node tools/compile.mjs; fi
if [ ! -f out/theme.raw ] || [ art/title.m4a -nt out/theme.raw ]; then ffmpeg -y -loglevel error -i art/title.m4a -af "volume=6dB,afade=t=in:st=0:d=0.03,afade=t=out:st=73.38:d=0.6" -ac 1 -ar 21845 -f s8 out/theme.raw; fi
flags="-ffreestanding -fno-builtin -fno-common -nostdlib -fno-unwind-tables -fno-stack-protector -Wall -Wno-misleading-indentation -Wno-unused-function -Iout"
arm-none-eabi-gcc -mcpu=arm7tdmi -mthumb-interwork -mthumb -Os $flags -Wl,-T,src/cart.ld src/boot.s src/pcm.s src/play.c out/gfx.c -lgcc -o out/game.elf
arm-none-eabi-size out/game.elf
arm-none-eabi-objcopy -O binary out/game.elf ../Chimebound.gba
gbafix ../Chimebound.gba -tCHIMEBOUND -cACHB -m01 -p
if [ "${1:-}" = rom ]; then exit; fi
clang-19 --target=wasm32 -O2 $flags -DWEB -Wl,--no-entry,--export-all,--allow-undefined src/play.c out/gfx.c -o out/game.wasm
node tools/web.mjs
