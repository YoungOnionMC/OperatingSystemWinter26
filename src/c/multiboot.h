#ifndef MULTIBOOT_H
#define MULTIBOOT_H

#include <stdint.h>



struct multiboot_tag {
    uint32_t type;
    uint32_t size;
};

struct multiboot_info {
    uint32_t total_size;
    uint32_t reserved;
    struct multiboot_tag tags[0];
};

struct multiboot_mmap_entry {
    uint64_t base;
    uint64_t length;
    uint32_t type;
    uint32_t reserved;
};

struct multiboot_tag_mmap {
    uint32_t type, size, entry_size, entry_version;
    struct multiboot_mmap_entry entries[0]; 
};


#endif