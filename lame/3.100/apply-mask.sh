#!/usr/bin/env bash
# Input must be a fresh extraction of the verified 3.100 source archive.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
patch --batch --forward --fuzz=0 -d "$1" -p1 < "$here/lame-mask.patch"
cp "$here/mask-index.h" "$1/libmp3lame/"
