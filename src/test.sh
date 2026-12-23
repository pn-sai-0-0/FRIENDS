set -eu
gcc -std=c11 -Wall -Wextra -O2 -fno-builtin test.c -o check -lm -l:libEGL.so.1
EGL_PLATFORM=surfaceless ./check "$@"
