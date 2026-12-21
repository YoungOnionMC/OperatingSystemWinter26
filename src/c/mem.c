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

struct free_header {
    char TAG[4];
    uint32_t size;
    struct free_header* previous;
    struct free_header* next;
};

struct used_header {
    char TAG[4];
    uint32_t size; // Total size, including header, to free
};

struct free_header* first_free = NULL;
struct free_header* last_free = NULL;


struct free_header* iterate_list(uint32_t size);
struct free_header* create_new_struct(uint32_t size);

void* malloc(uint32_t size){
    // make it possible to free smaller size blocks
    // also 8 byte align it
    size = (size + sizeof(struct used_header) + 7) & ~7;
    if(size < sizeof(struct free_header)) size = sizeof(struct free_header);

    // TODO: allow malloc for size>PAGE_SIZE-32

    // iterate through all our structs until we find one with enough size
    // if we don't find one with enough size, put a new struct at the end and then defragment
    struct free_header* free_header = iterate_list(size);
    if(free_header == NULL){
        free_header = create_new_struct(size);
        if(first_free == NULL){
            first_free = free_header;
        }
    }

    struct free_header old = *free_header;
    if (old.size - size < sizeof(struct free_header)) {
        // leftover can't hold a header: hand out the whole block
        size = old.size;
        if (old.previous != NULL) old.previous->next = old.next; else first_free = old.next;
        if (old.next != NULL) old.next->previous = old.previous; else last_free = old.previous;
    } else {
        // Insert new header
        struct free_header* new_header = (struct free_header*)((char*)free_header + size);
        new_header->TAG[0] = 'F';
        new_header->TAG[1] = 'R';
        new_header->TAG[2] = 'E';
        new_header->TAG[3] = 'E';
        new_header->size = old.size - size;
        new_header->previous = old.previous;
        new_header->next = old.next;
        if (old.previous != NULL) old.previous->next = new_header; else first_free = new_header;
        if (old.next != NULL) old.next->previous = new_header; else last_free = new_header;
    }

    struct used_header* used_header = (void*)free_header;
    used_header->TAG[0] = 'U';
    used_header->TAG[1] = 'S';
    used_header->TAG[2] = 'E';
    used_header->TAG[3] = 'D';
    used_header->size = size;

    return (void*) free_header + sizeof(struct used_header);
}

struct free_header* iterate_list(uint32_t size){
    struct free_header* current = first_free;
    while (current != NULL) {
        if (current->size >= size){
            return current;
        }
        current = current->next;
    }
    return NULL;
}

struct free_header* create_new_struct(uint32_t size){
    // this allocates from pagetop+1 to pagetop+FRAME_SIZE
    uint32_t err = map_page((uint32_t) pagetop+1, pmm_alloc_frame(), PAGE_WRITABLE);
    // TODO: error handling
    //if(err != 1) return 0;
    // First byte of the new page
    struct free_header* new_struct_loc = pagetop+1; 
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

static void merge(struct free_header* prev, struct free_header* curr, struct free_header* next){
    // Potentially merge next into curr
    if (next != NULL){
        if ((char*)curr + curr->size == (char*)next){
            curr->size += next->size;
            curr->next = next->next;
            if(next != NULL)
                next->previous = prev;
            else
                last_free = curr;
        }
    }
    // Potentially merge curr into prev
    if (prev != NULL){
        if ((char*)prev + prev->size == (char*)curr){
            prev->size += curr->size;
            prev->next = curr->next;
            if(prev->next != NULL)
                prev->next->previous = prev;
            else
                last_free = prev;
        }
    }
}

void free(void* addr) {
    struct used_header* used_struct = addr - sizeof(struct used_header);
    uint32_t size_to_free = used_struct->size;
    struct free_header* free_struct = (struct free_header*) used_struct;
    free_struct->TAG[0] = 'F';
    free_struct->TAG[1] = 'R';
    free_struct->TAG[2] = 'E';
    free_struct->TAG[3] = 'E';
    free_struct->size = size_to_free;

    struct free_header* prev = NULL;
    struct free_header* next = first_free;
    while (next != NULL && next < free_struct) {
        prev = next;
        next = next->next;
    }

    free_struct->previous = prev;
    free_struct->next = next;
    if (prev != NULL) 
        prev->next = free_struct; 
    else 
        first_free = free_struct;
    if (next != NULL) 
        next->previous = free_struct; 
    else 
        last_free = free_struct;
    merge(prev, free_struct, next);
}