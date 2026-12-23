set -euo pipefail
gcc -std=c11 -Wall -Wextra -O2 -fno-builtin test.c -o video_test -lm -l:libEGL.so.1
EGL_PLATFORM=surfaceless ./video_test v | ffmpeg -y -v error -f rawvideo -pix_fmt rgb24 -s 832x468 -framerate 20 -i pipe:0 -pix_fmt yuv420p -c:v libx264 -preset fast -crf 17 -movflags +faststart "$1"
