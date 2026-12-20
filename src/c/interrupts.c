#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "interrupts.h"
#include "terminalio.h"
#include "pic.h"
#include "io.h"
#include "ps2.h"
#include "kernel.h"

__attribute__((aligned(0x10))) 
static idt_entry_t idt[256];
static idtr_t idtr;
static volatile uint32_t timer_ticks = 0;

uint32_t get_timer_ticks() {
    return timer_ticks;
}

void exception_handler(struct interrupt_frame *frame) {
    if (frame->vector < 32) {
        if(frame->vector == 14){ // PAGE FAULT
            terminal_writestring("Page fault\nCR2: ");
            terminal_writehexdoubleword(READ_REG(cr2));
            terminal_writestring("\nError code: ");
            terminal_writehexdoubleword(frame->error_code);
            terminal_writestring("\nEIP: ");
            terminal_writehexdoubleword(frame->eip);
        }
        __asm__ volatile ("cli; hlt"); // Completely hangs the computer
    } else if (frame->vector < 48) {
        uint8_t irq = frame->vector - 32;
        if (irq == 7 && !(pic_get_isr() & (1<<7)))
            return;
        if (irq == 15 && !(pic_get_isr() & (1<<15))) {
            outb(PIC1_COMMAND, PIC_EOI);
            return;
        }
        if (irq == 0) {
            timer_ticks++;
        }
        if (irq == 1) {
            uint8_t scancode = inb(0x60);
            ps2_send_scancode(scancode);
        }
        PIC_sendEOI(irq);
    }
}


void idt_set_descriptor(uint8_t vector, void* isr, uint8_t flags);
void idt_set_descriptor(uint8_t vector, void* isr, uint8_t flags) {
    idt_entry_t* descriptor = &idt[vector];

    descriptor->isr_low        = (uint32_t)isr & 0xFFFF;
    descriptor->kernel_cs      = 0x08; // this value can be whatever offset your kernel code selector is in your GDT
    descriptor->attributes     = flags;
    descriptor->isr_high       = (uint32_t)isr >> 16;
    descriptor->reserved       = 0;
}

#define IDT_MAX_DESCRIPTORS 256
static bool vectors[IDT_MAX_DESCRIPTORS];

extern void* isr_stub_table[];

void idt_init(void);
void idt_init() {
    idtr.base = (uintptr_t)&idt[0];
    idtr.limit = (uint16_t)sizeof(idt_entry_t) * IDT_MAX_DESCRIPTORS - 1;

    for (unsigned int vector = 0; vector < IDT_MAX_DESCRIPTORS; vector++) {
        idt_set_descriptor(vector, isr_stub_table[vector], 0x8E);
        vectors[vector] = true;
    }

    __asm__ volatile ("lidt %0" : : "m"(idtr)); // load the new IDT
}
