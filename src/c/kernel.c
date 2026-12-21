#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "pic.h"
#include "interrupts.h"
#include "terminalio.h"
#include "ps2.h"
#include "kernel.h"
#include "multiboot.h"
#include "pmm.h"
#include "paging.h"
#include "mem.h"
#include "printf.h"

uint32_t get_eip(){
	uint32_t eip;
	__asm__ volatile ("call 1f\n1:\tpop %0" : "=r"(eip));
	return eip;
}



void kernel_main(uint32_t magic, struct multiboot_info* mbi) {
    terminal_initialize();
	PIC_remap(0x20, 0x28);
	ps2_setup();
	pmm_init(mbi);
	paging_init();

	printf("%%s: %s\n", "test");
	printf("%%c: %c\n", 'L');
	printf("%%d: %d\n", 12345678);
	printf("%%x: 0x%x\n", 0x12345678);
	printf("%%p: %p\n", malloc(1));
	printf("%%p: %p\n", malloc(1));

	terminal_writestring("Kernel end: ");
	terminal_writehexdoubleword((int)kernel_end);
	terminal_writestring("\n");

	__asm__ volatile ("sti");

	
	terminal_writestring("EIP: ");
	terminal_writehexdoubleword(get_eip());
	terminal_writestring("\n");

    terminal_writestring("Hello, Onion >:) !\nSecond line stuff\n");
	printf("\n\nThe character test: %c\n", 'A');

	for(;;) {
		__asm__ volatile ("hlt");

		size_t row = terminal_getrow(), col = terminal_getcol();
		terminal_setrow(10);
		terminal_setcol(0);
		terminal_writestring("ticks: ");
		terminal_writehexdoubleword(get_timer_ticks());
		terminal_setrow(row);
		terminal_setcol(col);
	}
}