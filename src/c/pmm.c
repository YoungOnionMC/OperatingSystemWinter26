#include "pmm.h"



extern char kernel_end[];

#define FRAME_SIZE 4096u
#define FRAME_COUNT (1u << 20)
#define BITMAP_WORDS (FRAME_COUNT / 32)

static uint32_t bitmap[BITMAP_WORDS];
static uint32_t free_frames;

static void mark_used(uint32_t frame) {
    uint32_t bit = 1 << (frame % 32);
    if (!(bitmap[frame / 32] & bit)) {
        bitmap[frame / 32] |= bit;
        free_frames--;
    }
}

static void mark_free(uint32_t frame) {
    uint32_t bit = 1 << (frame % 32);
    if (bitmap[frame / 32] & bit) {
        bitmap[frame / 32] &= ~bit;
        free_frames++;
    }
}

static void free_region(uint64_t base, uint64_t length) {
    uint64_t first = (base + FRAME_SIZE - 1) >> 12;
    uint64_t end = (base + length) >> 12;
    if (end > FRAME_COUNT) {
        end = FRAME_COUNT;
    }
    for (size_t f = first; f < end; f++) {
        mark_free((uint32_t)f);
    }
}

static void reserve_region(uint32_t start, uint32_t end) {
    for (size_t f = start >> 12; f < (end + FRAME_SIZE - 1) >> 12; f++) {
        mark_used(f);
    }
}

void pmm_init(struct multiboot_info* mbi) {
    for (size_t i = 0; i < BITMAP_WORDS; i++) {
        bitmap[i] = 0xFFFFFFFF;
    }

    free_frames = 0;

    uint32_t tag_address = (uint32_t)mbi + 8;
    for (;;) {
        struct multiboot_tag* tag = (struct multiboot_tag*)tag_address;
        if (tag->type == 0) {
            break;
        }
        if (tag->type == 6) {
            struct multiboot_tag_mmap* mmap = (struct multiboot_tag_mmap*)tag;
            for (size_t e = (size_t)mmap->entries; e < tag_address + tag->size; e += mmap->entry_size) {
                struct multiboot_mmap_entry* entry = (struct multiboot_mmap_entry*)e;
                if (entry->type == 1) {
                    free_region(entry->base, entry->length);
                }
            }
        }
        tag_address += (tag->size + 7) & ~7;
    }

    reserve_region(0, (uint32_t)kernel_end);
    reserve_region((uint32_t)mbi, (uint32_t)mbi + mbi->total_size);
}

uint32_t pmm_alloc_frame(void) {
    for (size_t i = 0; i < BITMAP_WORDS; i++) {
        if (bitmap[i] == 0xFFFFFFFF) continue;
        uint32_t frame = i * 32 + __builtin_ctz(~bitmap[i]);
        mark_used(frame);
        return frame * FRAME_SIZE;
    }
    return 0;
}

void pmm_free_frame(uint32_t addr) {
    mark_free(addr / FRAME_SIZE);
}

uint32_t pmm_free_count(void) {
    return free_frames;
}
