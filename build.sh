#!/bin/bash
set -e
rm -rf build/
mkdir build/
i686-elf-as src/boot.s -o build/boot.o
for i in `ls src/c/*.c | cut -d\/ -f3 | cut -d\. -f1`; do
    i686-elf-gcc -c src/c/$i.c -o build/$i.o -masm=intel -std=gnu99 -ffreestanding -O2 -Wall -Wextra;
done
i686-elf-gcc -T src/linker.ld -o build/myos -ffreestanding -O2 -nostdlib build/*.o -lgcc
mkdir -p build/isodir/boot/grub
cp build/myos build/isodir/boot/myos
cp src/grub.cfg build/isodir/boot/grub/
grub-mkrescue -o build/myos.iso build/isodir
qemu-system-i386 -cdrom build/myos.iso
