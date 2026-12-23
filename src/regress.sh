set -eu
cd "$(dirname "$0")"
python shade.py
bash build.sh
python asset_test.py
bash seating_test.sh
bash press_disk_test.sh
gcc -std=c11 -O2 -fno-builtin guide_test.c -lm -o guidetest
./guidetest
bash journey_test.sh
gcc -std=c11 -O2 -fno-builtin route_test.c -lm -o southtest
./southtest
gcc -std=c11 -O2 -fno-builtin crowd_test.c -lm -o crowdtest
./crowdtest
python abi_test.py
gcc -std=c11 -Wall -Wextra -O2 -fno-builtin test.c -o framecheck -lm -l:libEGL.so.1
export EGL_PLATFORM=surfaceless
./framecheck t
./framecheck a
./framecheck j
./framecheck e
./framecheck i
./framecheck f
if [ "${1:-}" = "frames" ]; then
 for mode in x r n m o k y b q s l d z u w c; do ./framecheck "$mode"; done
 python light_test.py
 python rain_pixels.py
 python press_pixels.py
fi
echo 'PASS selected development checks'
