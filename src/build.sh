set -eu
gcc -std=c11 -fno-builtin -mabi=ms -mno-red-zone -fno-ident -ffreestanding -fno-asynchronous-unwind-tables -ffunction-sections -fno-stack-protector -fpie -O2 -Wall -Wextra -Wframe-larger-than=3200 -c win.c -o game.o
python imports.py
ld -mi386pep -e start --stack 0x400000,0x10000 --subsystem windows --dynamicbase --nxcompat --no-insert-timestamp -s game.o imports.def -o ../FRIENDS.exe
