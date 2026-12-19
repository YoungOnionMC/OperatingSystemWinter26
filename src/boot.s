.intel_syntax noprefix
# from multiboot2.h
.set MAGIC, 0xE85250D6
.set MULTIBOOT_ARCHITECTURE_I386, 0x00000000 # I386
.set MULTIBOOT_HEADER_TAG_FRAMEBUFFER, 5
.set MULTIBOOT_HEADER_TAG_END, 0
.set MULTIBOOT_HEADER_TAG_OPTIONAL, 1

.section .multiboot
.align 8
multiboot_header:
.long MAGIC
.long MULTIBOOT_ARCHITECTURE_I386  
.long multiboot_header_end - multiboot_header
.long -(MULTIBOOT_ARCHITECTURE_I386 + (multiboot_header_end - multiboot_header) + MAGIC)

.align 8
        .short MULTIBOOT_HEADER_TAG_END
        .short 0
        .long 8
multiboot_header_end:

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

# Setup isr table
.altmacro
.macro stub_entry n
    .long isr_stub_\n
.endm

.global isr_stub_table
isr_stub_table:
.set i, 0
.rept 256
    stub_entry %i
    .set i, i+1
.endr
.noaltmacro


.section .text

# Setup isr entries for table referenced above
.macro isr_err_stub num
isr_stub_\num:
    # CPU already pushed an error code
    push \num               # vector number
    jmp isr_common
.endm

.macro isr_no_err_stub num
isr_stub_\num:
    push 0                  # dummy error code, so the layout matches
    push \num               # vector number
    jmp isr_common
.endm

isr_common:
    pusha
    push esp                # pointer to the frame, passed to the C handler
    call exception_handler
    add esp, 4
    popa
    add esp, 8              # drop vector number + error code
    iret

isr_no_err_stub 0
isr_no_err_stub 1
isr_no_err_stub 2
isr_no_err_stub 3
isr_no_err_stub 4
isr_no_err_stub 5
isr_no_err_stub 6
isr_no_err_stub 7
isr_err_stub    8
isr_no_err_stub 9
isr_err_stub    10
isr_err_stub    11
isr_err_stub    12
isr_err_stub    13
isr_err_stub    14
isr_no_err_stub 15
isr_no_err_stub 16
isr_err_stub    17
isr_no_err_stub 18
isr_no_err_stub 19
isr_no_err_stub 20
isr_no_err_stub 21
isr_no_err_stub 22
isr_no_err_stub 23
isr_no_err_stub 24
isr_no_err_stub 25
isr_no_err_stub 26
isr_no_err_stub 27
isr_no_err_stub 28
isr_no_err_stub 29
isr_err_stub    30
isr_no_err_stub 31

.altmacro
.set i, 32
.rept 224
    isr_no_err_stub %i
    .set i, i+1
.endr
.noaltmacro

# Actual start function

.global _start
.type _start, @function

# Kernel initialization code
_start:
    mov esp, offset stack_top

    # Save grub returned values
    push ebx # multiboot info pointer
    push eax # magic

    # Setup GDT Register
    push offset GDT_start
    push 1024
    call setupGDT
    pop eax
    pop eax

    # Initialize GDT
    push offset GDT_start
    call gdt_init
    pop eax

    # Reload Segment Registers
    call reloadSegments

    # Setup IDT
    call idt_init

    # Jump to kernel code
    call kernel_main

    1: hlt
    jmp 1b

# Functions

setupGDT:
   mov   AX, [ESP + 4]
   mov   [gdtr], AX
   mov   EAX, [ESP + 8]
   mov   [gdtr + 2], EAX
   lgdt  [gdtr]
   ret

reloadSegments:
   # Reload CS register containing code selector:
   jmp   0x08:.reload_CS # 0x08 is your code segment
.reload_CS:
   # Reload data segment registers:
   mov   AX, 0x10 # 0x10 is your data segment
   mov   DS, AX
   mov   ES, AX
   mov   FS, AX
   mov   GS, AX
   mov   SS, AX
   ret

.size _start, . - _start


