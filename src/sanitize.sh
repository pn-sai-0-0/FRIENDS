set -eu
cd "$(dirname "$0")"
out=$(mktemp -d)
trap 'rm -f "$out/simulation" "$out/seating"; rmdir "$out"' EXIT
build_test(){
 gcc -std=c11 -O1 -fno-builtin -fno-omit-frame-pointer -fsanitize=undefined,address -fno-sanitize-recover=all -no-pie -g "$1" -o "$out/$2" -lm -l:libEGL.so.1
}
build_test test.c simulation
for run in t e a j i f;do "$out/simulation" "$run";done
build_test seating_test.c seating
"$out/seating"
echo 'PASS address and undefined-behaviour checks of simulation and seated rigs'
