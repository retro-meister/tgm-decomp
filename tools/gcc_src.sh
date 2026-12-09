#!/usr/bin/env bash
# Print the path of the unpacked GCC 2.7.2-cdk source (the exact source of our cc1),
# downloading it into .tools/gcc-src/ the first time.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DEST="$ROOT/.tools/gcc-src"
SRC="$DEST/cdk-gcc-b18"
if [ ! -f "$SRC/reorg.c" ]; then
    mkdir -p "$DEST"
    curl -fsSL "https://github.com/decompals/old-gcc/releases/download/0.14/b18.tar.gz" | tar xz -C "$DEST"
fi
echo "$SRC"
