set -eu
gcc -std=c11 -Wall -Wextra -O2 -fno-builtin seating_test.c -o seating_test -lm -l:libEGL.so.1
./seating_test
