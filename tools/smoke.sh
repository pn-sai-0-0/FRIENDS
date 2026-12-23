#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/../src"
scratch="$(mktemp -d)"
trap 'rm -rf "$scratch"' EXIT
gcc -std=c11 -O2 -fno-builtin guide_test.c -lm -o "$scratch/guide"
"$scratch/guide"
bash press_disk_test.sh
echo "PASS repository smoke tests"
