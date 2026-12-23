set -eu
gcc -std=c11 -fno-builtin -O2 journey_test.c -o journey_test -lm
./journey_test
