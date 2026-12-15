#include "common.h"

/* mALLOPt of the game's dlmalloc 2.7 allocator (no mmap): grow top via MORECORE */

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

extern struct malloc_state D_0072D858;
void func_00102608(mstate av);

#define MINSIZE 16
#define request2size(req) \
    (((req) + 4 + 15 < MINSIZE) ? MINSIZE : ((req) + 4 + 15) & ~15)
#define set_max_fast(M, s) \
    (M)->max_fast = (((s) == 0) ? 8 : request2size(s)) | ((M)->max_fast & 3)

s32 func_0010321C(s32 param_number, s32 value)
{
    mstate av = &D_0072D858;

    func_00102608(av);
    switch (param_number) {
    case 1:
        if ((u32)value <= 80) {
            set_max_fast(av, (u32)value);
            return 1;
        }
        return 0;
    case -1:
        av->trim_threshold = value;
        return 1;
    case -2:
        av->top_pad = value;
        return 1;
    case -3:
        av->mmap_threshold = value;
        return 1;
    case -4:
        if (value != 0)
            return 0;
        av->n_mmaps_max = value;
        return 1;
    default:
        return 0;
    }
}
