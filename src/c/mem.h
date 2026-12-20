#ifndef MEM_H
#define MEM_H
#include <stdint.h>
void* malloc(uint32_t size);
void free(void* addr);
#endif