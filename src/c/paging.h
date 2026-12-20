#ifndef PAGING_H
#define PAGING_H
#include <stdint.h>


#define PAGE_PRESENT 0x1u
#define PAGE_WRITABLE 0x2u


void paging_init(void);
int map_page(uint32_t virt, uint32_t phys, uint32_t flags);
#endif
