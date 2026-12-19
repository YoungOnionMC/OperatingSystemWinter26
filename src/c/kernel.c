#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "pic.h"
#include "interrupts.h"
#include "terminalio.h"
#include "ps2.h"

#define READ_REG(reg) ({                                  \
	uint32_t _v;                                          \
	__asm__ volatile ("mov %0, " #reg : "=r"(_v));        \
	_v; })

uint32_t get_eip(){
	uint32_t eip;
	__asm__ volatile ("call 1f\n1:\tpop %0" : "=r"(eip));
	return eip;
}

struct multiboot_tag {
    uint32_t type;
    uint32_t size;
};

struct multiboot_info {
    uint32_t total_size;
    uint32_t reserved;
    struct multiboot_tag tags[0];
};

void kernel_main(uint32_t magic, struct multiboot_info* mbi) {
    terminal_initialize();
	PIC_remap(0x20, 0x28);
	ps2_setup();
	__asm__ volatile ("sti");

	terminal_writestring("MBI->total_size: ");
	terminal_writedoubleword(mbi->total_size);
	terminal_writestring("\n");
	terminal_writestring("MBI->reserved: ");
	terminal_writedoubleword(mbi->reserved);
	terminal_writestring("\n");

	terminal_writestring("EIP: ");
	terminal_writedoubleword(get_eip());
	terminal_writestring("\n");

    terminal_writestring("Hello, Onion >:) !\nSecond line stuff\n");

	terminal_writestring("EIP: ");
	terminal_writedoubleword(get_eip());
	terminal_writestring("\n");
	terminal_writestring("SS: ");
	terminal_writedoubleword(READ_REG(ds));
	terminal_writestring("\n");
	terminal_writestring("CS: ");
	terminal_writedoubleword(READ_REG(cs));
	terminal_writestring("\n");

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