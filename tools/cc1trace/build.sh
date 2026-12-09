#!/bin/bash
# Build an instrumented gcc-2.7.2-cdk cc1 into .tools/cc1trace/cc1.
# Same source and patches as decompals/old-gcc's macOS build, plus sched-trace.patch,
# which adds ";; TRACE sorted" lines (priority, tie-break class, luid) to -dS dumps,
# and regalloc-trace.patch, which adds ";; RA" lines (global-alloc inputs per allocno) to -dg dumps.
# whatif.patch adds env-gated what-if switches (no effect unless set): WI_NONLOCAL=",N,M," makes pseudos N, M
# non-local in local-alloc (global-alloc colours them), WI_NOLB1/WI_NOLB2=1 drop the loop-note scheduling barrier
# in sched1/sched2, WI_DROPDEP="A:B,..." removes the dependence of insn uid A on uid B in sched2.
# Run one with TGMJ_CC1=.tools/cc1trace/cc1 uv run tools/match.py ... to test a compiler state.
# Output is byte-identical to the normal cc1. Requires: brew install byacc
set -e

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
HERE="$ROOT/tools/cc1trace"
OUT="$ROOT/.tools/cc1trace"
OLDGCC_REV=cf70ec58bce58128732062bc9930045c82904cbb
WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

command -v byacc >/dev/null || { echo "byacc is required: brew install byacc" >&2; exit 1; }
export PATH="/opt/homebrew/bin:/usr/bin:/bin:/usr/sbin:/sbin"
unset CC CXX

cd "$WORK"
git init -q oldgcc
git -C oldgcc fetch -q --depth 1 https://github.com/decompals/old-gcc "$OLDGCC_REV"
git -C oldgcc checkout -q FETCH_HEAD
PATCHES="$WORK/oldgcc/patches"
curl -fsSL "https://github.com/decompals/old-gcc/releases/download/0.14/b18.tar.gz" | tar xz
cd cdk-gcc-b18

sed -i '' 's/^extern int sys_nerr;/extern const int sys_nerr;/' gcc.c
patch -u -p1 Makefile.in -i "$PATCHES/Makefile-2.7.2-cdk.in.patch"
patch -u -p1 obstack.h -i "$PATCHES/obstack-2.7.2-cdk.h.patch"
patch -u -p1 config/mips/mips.h -i "$PATCHES/mipsel-2.7-cdk.patch"
patch -su -p1 < "$PATCHES/psx-2.7.2-cdk.patch"
patch -u -p1 < "$HERE/sched-trace.patch"
patch -u -p1 < "$HERE/regalloc-trace.patch"
patch -u -p1 < "$HERE/lalloc-trace.patch"
patch -u -p1 < "$HERE/whatif.patch"

chmod +w config.guess config.sub
curl -fsL "https://raw.githubusercontent.com/gcc-mirror/gcc/74af13c174714dd3b9f1ded4b39955f003c16361/config.guess" -o config.guess
curl -fsL "https://raw.githubusercontent.com/gcc-mirror/gcc/6fad101f3063d722e3348d07dc93cf737f8709e4/config.sub" -o config.sub
chmod +x config.guess config.sub
perl -0pi -e 's/\| hiux\* \| abug \| nacl\*/| psx* | hiux* | abug | nacl*/' config.sub
cp "$PATCHES/xm-darwin.h" config/
chmod +w configure
awk '/^\t\*\)$/ { buf=$0; next }
     buf != "" { if (!done && /echo.*Configuration.*not supported/) {
       print "\t*-apple-darwin*)"; print "\t\txm_file=xm-darwin.h"
       print "\t\tfixincludes=Makefile.in"; print "\t\t;;"; done=1 }
       print buf; buf="" } { print }' configure > configure.tmp
mv configure.tmp configure
chmod +x configure

./configure --target=mips-sony-psx --prefix=/opt/cross --with-endian-little \
    --with-gnu-as --disable-gprof --disable-gdb --disable-werror >/dev/null
cc -std=gnu89 -c "$PATCHES/eprintf-darwin.c" -o eprintf-darwin.o
make cc1 CFLAGS="-std=gnu89 -w -Wno-int-conversion -Wno-implicit-function-declaration -Wno-return-mismatch" \
    LDFLAGS="$PWD/eprintf-darwin.o" >/dev/null

mkdir -p "$OUT"
cp cc1 "$OUT/cc1"
echo "built $OUT/cc1"
echo "usage: $OUT/cc1 -O2 -G0 -quiet -mcpu=3000 -mgas -msoft-float -dS -dumpbase <name> <file.i> -o <out.s>"
