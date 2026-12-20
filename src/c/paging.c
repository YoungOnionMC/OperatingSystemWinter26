#include <stdint.h>
#include "pmm.h"
#include "paging.h"

#define PAGE_PRESENT 0x1u
#define PAGE_WRITABLE 0x2u

static uint32_t* alloc_table(void){
    uint32_t* table = (uint32_t*)pmm_alloc_frame();
    if (!table) return 0;
    for (int i = 0; i < 1024; i++) table[i] = 0;
    return table;
}

void paging_init(void){
    uint32_t* dir   = alloc_table();
    uint32_t* table = alloc_table();

    for (uint32_t i = 1; i < 1024; i++) {
        table[i] = (i * 4096) | PAGE_PRESENT | PAGE_WRITABLE; 
    }

    dir[0]    = (uint32_t) table | PAGE_PRESENT | PAGE_WRITABLE;
    dir[1023] = (uint32_t) dir | PAGE_PRESENT | PAGE_WRITABLE;

    __asm__ volatile ("mov cr3, %0" : : "r"(dir) : "memory");
    uint32_t cr0;
    __asm__ volatile ("mov %0, cr0" : "=r"(cr0));
    __asm__ volatile ("mov cr0, %0" : : "r"(cr0 | 0x80000000u) : "memory");
}

#define PAGE_DIR      ((volatile uint32_t*)0xFFFFF000)
#define PAGE_TABLE(n) ((volatile uint32_t*)(0xFFC00000u + (n) * 4096u))

// invalidate page cache for address
static void invlpg(uint32_t addr) {
    __asm__ volatile ("invlpg [%0]" : : "r"(addr) : "memory");
}

int map_page(uint32_t virt, uint32_t phys, uint32_t flags) {
    uint32_t d = virt >> 22, t = (virt >> 12) & 0x3FF;

    if (!(PAGE_DIR[d] & PAGE_PRESENT)) {
        uint32_t frame = pmm_alloc_frame();
        if (!frame) return 0;
        PAGE_DIR[d] = frame | PAGE_PRESENT | PAGE_WRITABLE;
        invlpg((uint32_t)PAGE_TABLE(d));
        for (int i = 0; i < 1024; i++) PAGE_TABLE(d)[i] = 0;
    }
    PAGE_TABLE(d)[t] = (phys & ~0xFFFu) | flags | PAGE_PRESENT;
    invlpg(virt);
    return 1;
}