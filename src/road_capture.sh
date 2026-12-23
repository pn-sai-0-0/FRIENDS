set -euo pipefail
gcc -std=c11 -Wall -Wextra -O2 -fno-builtin road_capture.c -o road_capture -lm -l:libEGL.so.1
EGL_PLATFORM=surfaceless ./road_capture | ffmpeg -y -v error -f rawvideo -pix_fmt rgb24 -s 1088x612 -framerate 20 -i pipe:0 -pix_fmt yuv420p -c:v libx264 -threads 2 -preset fast -crf 15 -movflags +faststart "$1"
