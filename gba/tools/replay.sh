#!/bin/sh
set -e
D=${ARMROOT:-/tmp/arm/usr}
export LD_LIBRARY_PATH=$D/lib/x86_64-linux-gnu
sym(){ "$D"/bin/arm-none-eabi-nm out/game.elf | awk -v s=$1 '$3==s{print $1}'; }
export FRAME=$(sym frame)
{ cat out/$1.keys; echo '!' ;echo "? $(sym mode)"; echo "? $(sym frame)";echo "? $(sym zone)";echo "? $(sym room)";echo "? $(sym bossHP)"; } |tools/test.sh |grep -v 'GBA DMA'
