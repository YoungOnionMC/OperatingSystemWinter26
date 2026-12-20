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

	
	terminal_writestring("Kernel end: ");
	terminal_writedoubleword((int)kernel_end);
	terminal_writestring("\n");

	terminal_writestring("MBI->total_size: ");
	terminal_writedoubleword(mbi->total_size);
	terminal_writestring("\n");

	terminal_writestring("MBI->reserved: ");
	terminal_writedoubleword(mbi->reserved);
	terminal_writestring("\n");
	
	terminal_writestring("Free Frames: ");
	terminal_writedoubleword(pmm_free_count());
	terminal_writestring("\n");

	uint32_t a = pmm_alloc_frame();
	uint32_t b = pmm_alloc_frame();
	terminal_writestring("Frame A: ");
	terminal_writedoubleword(a);
	terminal_writestring("\n");
	pmm_free_frame(a);

	terminal_writestring("Frame B: ");
	terminal_writedoubleword(b);
	terminal_writestring("\n");

	
	terminal_writestring("Frame A: ");
	terminal_writedoubleword(pmm_alloc_frame());
	terminal_writestring("\n");

	__asm__ volatile ("sti");

	
	terminal_writestring("EIP: ");
	terminal_writedoubleword(get_eip());
	terminal_writestring("\n");

    terminal_writestring("Hello, Onion >:) !\nSecond line stuff\n");

	for(;;) {
		__asm__ volatile ("hlt");

		size_t row = terminal_getrow(), col = terminal_getcol();
		terminal_setrow(10);
		terminal_setcol(0);
		terminal_writestring("ticks: ");
		terminal_writedoubleword(get_timer_ticks());
		terminal_setrow(row);
		terminal_setcol(col);
	}
}