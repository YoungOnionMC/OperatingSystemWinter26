.intel_syntax noprefix
.set ALIGN, 1<<0
.set MEMINFO, 1<<1
.set FLAGS, ALIGN | MEMINFO
.set MAGIC, 0x1BADB002
.set CHECKSUM, -(MAGIC + FLAGS)

.section .multiboot
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

.section .bss
.align 16
stack_bottom:
.skip 16384
stack_top:
.skip 16
GDT_start:
.skip 1024
GDT_end:


.section .data

gdtr: 
.word   0 # For limit storage
.double 0 # For base storage

.section .text
.global _start
.type _start, @function

# Kernel initialization code
_start:

mov esp, offset stack_top

# Setup GDT Register
push offset GDT_start
push 1024
call setGdt

# Initialize GDT
push offset GDT_start
call setup_table

# Reload Segment Registers
call reloadSegments

# Jump to kernel code
call kernel_main

cli
1: hlt
jmp 1b

# Functions

setGdt:
   MOV   AX, [ESP + 4]
   MOV   [gdtr], AX
   MOV   EAX, [ESP + 8]
   ADD   EAX, [ESP + 12]
   MOV   [gdtr + 2], EAX
   LGDT  [gdtr]
   RET

reloadSegments:
   # Reload CS register containing code selector:
   JMP   0x08:.reload_CS # 0x08 is your code segment
.reload_CS:
   # Reload data segment registers:
   MOV   AX, 0x10 # 0x10 is your data segment
   MOV   DS, AX
   MOV   ES, AX
   MOV   FS, AX
   MOV   GS, AX
   MOV   SS, AX
   RET

.size _start, . - _start


