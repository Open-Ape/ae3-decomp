#ifndef GAME_SYSTEM_DLMALLOC_HEAP_H
#define GAME_SYSTEM_DLMALLOC_HEAP_H

#include "common.h"

/*
 * The memory of the C library: malloc and free for everything that does not use the game's own MemoryManager (new and the
 * containers of the C++ library, Lua, the sound engine Sg2). It is Doug Lea's allocator, version 2.7, inside of one block of
 * 0x270000 bytes from the MemoryManager. All sizes are in bytes, all results are aligned to 16.
 *
 * Every function here switches interrupts off while it works.
 */

/* What mallinfo tells; the names are those of the System V library. */
typedef struct MallocInfo {
    s32 arena;              /* 0x00: taken from the block so far */
    s32 ordblks;            /* 0x04: number of free chunks that are not in a fastbin */
    s32 smblks;             /* 0x08: number of free chunks in the fastbins */
    s32 hblks;              /* 0x0C: number of mapped regions, always 0 */
    s32 hblkhd;             /* 0x10: bytes in mapped regions, always 0 */
    s32 usmblks;            /* 0x14: the most that was ever taken from the block */
    s32 fsmblks;            /* 0x18: bytes in the fastbins */
    s32 uordblks;           /* 0x1C: bytes in use */
    s32 fordblks;           /* 0x20: bytes that are free */
    s32 keepcost;           /* 0x24: bytes at the end that have never been used or are free again */
} MallocInfo;

/* Parameters of mallopt. */
enum MallocOption {
    M_MXFAST = 1,           /* the largest request that uses the fastbins, up to 80; 0 switches them off */
    M_TRIM_THRESHOLD = -1,
    M_TOP_PAD = -2,
    M_MMAP_THRESHOLD = -3,
    M_MMAP_MAX = -4         /* only 0 is allowed: there are no mapped regions here */
};

#ifdef __cplusplus
extern "C" {
#endif

void *malloc(u32 bytes);
void free(void *memory);
void *realloc(void *memory, u32 bytes);
/* Memory whose address is a multiple of `alignment`, a power of 2. */
void *memalign(u32 alignment, u32 bytes);
/* The numbers for the debug display ("HEAP") and for the check before an effect starts. */
MallocInfo mallinfo(void);

/* The rest of the library's functions; the game never calls them. */
void *valloc(u32 bytes);                    /* aligned to a page of 4096 */
void *pvalloc(u32 bytes);                   /* whole pages */
void *calloc(u32 count, u32 size);          /* filled with 0 */
void **independent_calloc(u32 count, u32 size, void **chunks);      /* many of one size, filled with 0 */
void **independent_comalloc(u32 count, u32 *sizes, void **chunks);  /* many of different sizes */
void cfree(void *memory);
s32 malloc_trim(u32 pad);
u32 malloc_usable_size(void *memory);
void malloc_stats(void);
s32 mallopt(s32 option, s32 value);

#ifdef __cplusplus
}
#endif

#endif
