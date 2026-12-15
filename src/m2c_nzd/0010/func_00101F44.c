#include "common.h"

/* sYSTRIm of the game's dlmalloc 2.7 allocator (no mmap): grow top via MORECORE */

typedef struct malloc_chunk {
    u32 prev_size;
    u32 size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
} *mchunkptr;

typedef struct malloc_state {
    u32 max_fast;
    mchunkptr fastbins[11];
    mchunkptr top;
    mchunkptr last_remainder;
    u8 bins[0x310];
    u32 trim_threshold;
    u32 top_pad;
    u32 mmap_threshold;
    s32 n_mmaps;
    s32 n_mmaps_max;
    s32 max_n_mmaps;
    u32 pagesize;
    u32 morecore_properties;
    u32 mmapped_mem;
    u32 sbrked_mem;
    u32 max_sbrked_mem;
    u32 max_mmapped_mem;
    u32 max_total_mem;
} *mstate;

#define MORECORE_FAILURE (-1)
#define MINSIZE 16

void *func_001014A8(s32 size);

s32 func_00101F44(u32 pad, mstate av)
{
    s32 top_size, extra, released;
    char *current_brk, *new_brk;
    u32 pagesz = av->pagesize;

    top_size = av->top->size & ~3;
    extra = ((top_size - pad - MINSIZE + (pagesz - 1)) / pagesz - 1) * pagesz;
    if (extra > 0) {
        current_brk = (char *)func_001014A8(0);
        if (current_brk == (char *)av->top + top_size) {
            func_001014A8(-extra);
            new_brk = (char *)func_001014A8(0);
            if (new_brk != (char *)MORECORE_FAILURE) {
                released = current_brk - new_brk;
                if (released != 0) {
                    av->sbrked_mem -= released;
                    av->top->size = (top_size - released) | 1;
                    return 1;
                }
            }
        }
    }
    return 0;
}
