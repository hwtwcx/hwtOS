clang -ffreestanding -fno-builtin -fno-stack-protector -fno-pic -nostdlib -c kernel.c -o kernel.elf
cp kernel.elf /home/hwt/hwtOS/uefirun/esp/
