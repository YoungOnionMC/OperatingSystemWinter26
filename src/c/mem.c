#include <stdint.h>
#include "paging.h"
#include "pmm.h"

#define start_addr 0x0000F000

// INVARIANTS:
// 1. there are never any 2 structs directly next to eachother
// 2. any memory allocated from the page table is either pointed at by a mem_header or in use
// 3. there is never a mem_header that is outside of the linked list


void* freebase = (void*) start_addr; // first free byte
void* pagetop  = (void*) start_addr-1; // last byte of last free frame

struct mem_header {
    char TAG[4];
    struct mem_header* previous;
    struct mem_header* next;
    uint32_t size;
};

struct mem_header* first_free = NULL;
struct mem_header* last_free = NULL;


struct mem_header* iterate_list(uint32_t size);
struct mem_header* create_new_struct(uint32_t size);

void* malloc(uint32_t size){
    // make it possible to free smaller size blocks
    if(size < sizeof(struct mem_header)) size = sizeof(struct mem_header);
    // TODO: allow malloc for size>PAGE_SIZE-32

    // iterate through all our structs until we find one with enough size
    // if we don't find one with enough size, put a new struct at the end and then defragment
    struct mem_header* free_header = iterate_list(size);
    if(free_header == NULL){
        free_header = create_new_struct(size);
        if(first_free == NULL){
            first_free = free_header;
        }
    }

    struct mem_header* new_header = (struct mem_header*) ((char*) free_header + size);
    
    struct mem_header old = *free_header;
    if(old.previous != NULL)
        old.previous->next = new_header;
    else
        first_free = new_header;
    if(old.next != NULL)
        old.next->previous = new_header;
    else
        last_free = new_header;
    new_header->size = old.size - size;  
    new_header->previous = old.previous;
    new_header->next = old.next;
    new_header->TAG[0] = 'F';
    new_header->TAG[1] = 'R';
    new_header->TAG[2] = 'E';
    new_header->TAG[3] = 'E';



    return (void*) free_header;
}

struct mem_header* iterate_list(uint32_t size){
    struct mem_header* current = first_free;
    while (current != NULL) {
        if (current->size >= size){
            return current;
        }
        current = current->next;
    }
    return NULL;
}

struct mem_header* create_new_struct(uint32_t size){
    // this allocates from pagetop+1 to pagetop+FRAME_SIZE
    uint32_t err = map_page((uint32_t) pagetop+1, pmm_alloc_frame(), PAGE_WRITABLE);
    
    //if(err != 1) return 0;
    // First byte of the new page
    struct mem_header* new_struct_loc = pagetop+1; 
    pagetop = pagetop + FRAME_SIZE;
    
    // create a new struct and put it at old_pagetop
    new_struct_loc->next = NULL;
    new_struct_loc->previous = last_free;
    if(last_free != NULL)
        last_free->next = new_struct_loc;
    new_struct_loc->TAG[0] = 'F';
    new_struct_loc->TAG[1] = 'R';
    new_struct_loc->TAG[2] = 'E';
    new_struct_loc->TAG[3] = 'E';
    new_struct_loc->size = FRAME_SIZE;

    last_free = new_struct_loc;
    return new_struct_loc;
}

void free(void* addr) {
    // nothing lol
}