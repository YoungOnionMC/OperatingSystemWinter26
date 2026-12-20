#include <stdint.h>
#include "paging.h"
#include "pmm.h"

#define start_addr 0x0000F000

int freebase = start_addr; // first free byte
int freetop = start_addr-1; // last byte of last free frame


void* malloc(uint32_t size){
    if (freebase + size > freetop) {
        // this allocates from freetop+1 to freetop+FRAME_SIZE
        int err = map_page(freetop+1, pmm_alloc_frame(), PAGE_WRITABLE);
        if(err != 1) return 0;
        freetop = freetop + FRAME_SIZE;
    }
    int new_addr = freebase;
    freebase += size;
    return (void*) new_addr;
}

void free(void* addr) {
    // nothing lol
}