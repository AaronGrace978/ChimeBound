#!/bin/sh
set -e
D=${ARMROOT:-/tmp/arm/usr}
export LD_LIBRARY_PATH=$D/lib/x86_64-linux-gnu
gcc -I$D/include tools/testcart.c -L$LD_LIBRARY_PATH -lmgba -o out/testcart
out/testcart ../Chimebound.gba "$@"
