#ifndef KERNEL_H
#define KERNEL_H
#define READ_REG(reg) ({                                  \
	uint32_t _v;                                          \
	__asm__ volatile ("mov %0, " #reg : "=r"(_v));        \
	_v; })
#endif