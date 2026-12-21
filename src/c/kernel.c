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

    char* my_string = malloc(7);
    char* my_string2 = malloc(7);
    my_string[0] = 0xAA;
    my_string[1] = 0xBB;
    my_string[2] = 0xCC;
    my_string[3] = 0xDD;
    my_string[4] = 0xEE;
    my_string[5] = 0xFF;
    my_string[6] = 0;
    my_string2[0] = 0xFF;
    my_string2[1] = 0xEE;
    my_string2[2] = 0xDD;
    my_string2[3] = 0xCC;
    my_string2[4] = 0xBB;
    my_string2[5] = 0xAA;
    my_string2[6] = 0;
    terminal_writestring(my_string);
    terminal_writestring("\naddr of mystring: ");
    terminal_writehexdoubleword((int)my_string);
    terminal_writestring("\naddr of mystring2: ");
    terminal_writehexdoubleword((int)my_string2);
    terminal_writestring("\n");
    terminal_dumphex(my_string-0x8, 0x60);
    terminal_writestring("\n");
	free(my_string);
	free(my_string2);
    terminal_dumphex(my_string-0x8, 0x60);
    terminal_writestring("\n");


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