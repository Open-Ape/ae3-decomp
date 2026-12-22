/* Allocate several elements at once: Doug Lea malloc 2.7, iALLOc (shared by independent_calloc and
 * independent_comalloc). func_00102018 = malloc body, func_00102608 = malloc_consolidate. */
#include "common.h"

typedef struct {
    u32 prev_size;
    u32 size;
} Chunk;

typedef struct {
    u32 max_fast;
    u8 pad04[0x354];
    s32 n_mmaps_max;
} MallocState;

extern MallocState D_0072D858;

void *func_00102018(u32 bytes);
void func_00102608(MallocState *av);
void *memset(void *dst, s32 value, u32 size);

#define MIN_CHUNK 16
#define ALIGN_MASK 15
#define PREV_INUSE 1
#define request2size(req) (((req) + 4 + ALIGN_MASK < MIN_CHUNK) ? MIN_CHUNK : ((req) + 4 + ALIGN_MASK) & ~ALIGN_MASK)
#define chunk2mem(p) ((void *)((u8 *)(p) + 8))
#define mem2chunk(mem) ((Chunk *)((u8 *)(mem) - 8))
#define chunk_at_offset(p, s) ((Chunk *)((u8 *)(p) + (s)))

void **func_00102CAC(u32 n_elements, u32 *sizes, s32 opts, void **chunks)
{
    MallocState *av = &D_0072D858;
    u32 element_size;
    u32 contents_size;
    u32 array_size;
    void *mem;
    Chunk *p;
    u32 remainder_size;
    void **marray;
    Chunk *array_chunk;
    s32 mmx;
    u32 size;
    u32 i;

    if (av->max_fast == 0) {
        func_00102608(av);
    }

    if (chunks != 0) {
        if (n_elements == 0) {
            return chunks;
        }
        marray = chunks;
        array_size = 0;
    } else {
        if (n_elements == 0) {
            return (void **)func_00102018(0);
        }
        marray = 0;
        array_size = request2size(n_elements * sizeof(void *));
    }

    if (opts & 1) {
        element_size = request2size(*sizes);
        contents_size = n_elements * element_size;
    } else {
        element_size = 0;
        contents_size = 0;
        for (i = 0; i != n_elements; ++i) {
            contents_size += request2size(sizes[i]);
        }
    }

    size = contents_size + array_size - ALIGN_MASK;

    mmx = av->n_mmaps_max;
    av->n_mmaps_max = 0;
    mem = func_00102018(size);
    av->n_mmaps_max = mmx;
    if (mem == 0) {
        return 0;
    }

    p = mem2chunk(mem);
    remainder_size = ((u32 *)mem)[-1] & ~3;

    if (opts & 2) {
        memset(mem, 0, remainder_size - 4 - array_size);
    }

    if (marray == 0) {
        array_chunk = chunk_at_offset(p, contents_size);
        marray = (void **)chunk2mem(array_chunk);
        array_chunk->size = (remainder_size - contents_size) | PREV_INUSE;
        remainder_size = contents_size;
    }

    for (i = 0;; ++i) {
        marray[i] = chunk2mem(p);
        if (i != n_elements - 1) {
            if (element_size != 0) {
                size = element_size;
            } else {
                size = request2size(sizes[i]);
            }
            remainder_size -= size;
            p->size = size | PREV_INUSE;
            p = chunk_at_offset(p, size);
        } else {
            p->size = remainder_size | PREV_INUSE;
            break;
        }
    }
    return marray;
}
