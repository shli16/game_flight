#!/bin/sh
# Simple build helper — run from anywhere:
#   ./scripts/build.sh
set -e
ROOT="$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
cmake -S . -B build
cmake --build build
echo "Run with: $ROOT/build/fligh"
