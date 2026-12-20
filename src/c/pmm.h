#ifndef PMM_H
#define PMM_H

#include <stdint.h>
#include <stddef.h>
#include "multiboot.h"

#define FRAME_SIZE 4096u

extern char kernel_end[];

void pmm_init(struct multiboot_info* mbi);

uint32_t pmm_alloc_frame(void);
void pmm_free_frame(uint32_t addr);
uint32_t pmm_free_count(void);


#endif