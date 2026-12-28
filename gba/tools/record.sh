#!/bin/sh
set -e
export FRAME=$(${ARMROOT:-/tmp/arm/usr}/bin/arm-none-eabi-nm out/game.elf | awk '$3=="frame"{print $1}')
python tools/reel.py
tools/test.sh /tmp/gb.raw /tmp/gb.rgba <out/capture.keys >/dev/null
ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgba -s 240x160 -r 16777216/280896 -i /tmp/gb.rgba -f s16le -ar 32768 -ac 1 -i /tmp/gb.raw -map 0:v -map 1:a -vf 'scale=1200:800:flags=neighbor' -af 'alimiter=limit=0.88:level=0' -c:v libx264 -preset veryfast -crf 16 -pix_fmt yuv420p -c:a aac -b:a 128k -movflags faststart ../Chimebound-GBA.mp4
ffprobe -v error -show_entries stream=codec_name,duration,width,height ../Chimebound-GBA.mp4
ffmpeg -loglevel error -y -i ../Chimebound-GBA.mp4 -vf 'fps=1/3,scale=240:160,tile=4x6' -frames:v 1 /tmp/capture.png
