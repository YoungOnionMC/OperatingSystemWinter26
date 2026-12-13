#!/bin/bash
set -e
mkdir -p build/
i686-elf-as src/boot.s -o build/boot.o
i686-elf-gcc -c src/kernel.c -o build/kernel.o -masm=intel -std=gnu99 -ffreestanding -O2 -Wall -Wextra
i686-elf-gcc -c src/gdt_segment.c -o build/gdt_segment.o -masm=intel -std=gnu99 -ffreestanding -O2 -Wall -Wextra
i686-elf-gcc -T src/linker.ld -o build/myos -ffreestanding -O2 -nostdlib build/boot.o build/kernel.o build/gdt_segment.o -lgcc
mkdir -p build/isodir/boot/grub
cp build/myos build/isodir/boot/myos
cp src/grub.cfg build/isodir/boot/grub/
grub-mkrescue -o build/myos.iso build/isodir
qemu-system-i386 -cdrom build/myos.iso
