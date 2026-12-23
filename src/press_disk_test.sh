set -eu
cd "$(dirname "$0")"
scratch=$(mktemp -d)
trap 'rm -f "$scratch/savecheck" "$scratch/Eight.sav" "$scratch/Eight.tmp"; rmdir "$scratch"' EXIT
gcc -std=c11 -Wall -Wextra -O2 -fno-builtin -ffunction-sections -fdata-sections -Wl,--gc-sections press_disk_test.c -lm -o "$scratch/savecheck"
(cd "$scratch"; ./savecheck)
