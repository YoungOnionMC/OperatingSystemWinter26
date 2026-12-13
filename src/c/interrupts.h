#ifndef INTERRUPTS_H
#define INTERRUPTS_H
#include <stdint.h>
#include <stdbool.h>

typedef struct {
	uint16_t    isr_low;      // The lower 16 bits of the ISR's address
	uint16_t    kernel_cs;    // The GDT segment selector that the CPU will load into CS before calling the ISR
	uint8_t     reserved;     // Set to zero
	uint8_t     attributes;   // Type and attributes; see the IDT page
	uint16_t    isr_high;     // The higher 16 bits of the ISR's address
} __attribute__((packed)) idt_entry_t;

typedef struct {
	uint16_t	limit;
	uint32_t	base;
} __attribute__((packed)) idtr_t;



struct interrupt_frame {
    uint32_t edi, esi, ebp, esp_dummy, ebx, edx, ecx, eax; // pusha
    uint32_t vector;
    uint32_t error_code;
    uint32_t eip, cs, eflags;                              // pushed by CPU
};

void exception_handler(struct interrupt_frame *frame);

uint32_t get_timer_ticks();

#endif