#ifndef GAME_SYSTEM_MEMORY_MANAGER_H
#define GAME_SYSTEM_MEMORY_MANAGER_H

#include "common.h"

/*
 * The memory manager: the big heap of the game, from the end of the program up to 0x1FA0000. Everything that is large or
 * lives as long as a mode of the game comes from here: models, textures, tables, scripts, files. Small C++ objects come
 * from `new` and malloc, which get their own region out of this heap.
 *
 * The display for the developers calls it "REGN" (and the memory of malloc "HEAP").
 *
 * The unit is 128 bytes: sizes are rounded up to it, every block is aligned to it, and one more unit in front of the
 * block holds its header. So a block can be filled and sent by DMA as it is.
 *
 * Used blocks are kept in groups. A mode of the game ("Title", "ApeFist", "secret") pushes a group when it begins and pops
 * it at its end; a block belongs to the group that was the current one when it was allocated. The end of a group frees nothing.
 * The groups probably served to find what was left over: the functions that go through them are still there, without any output.
 */

/* What is in HeapBlock::state. */
enum HeapBlockState {
    HEAP_BLOCK_FREE = 0x7531,
    HEAP_BLOCK_USED = 0xFDB9
};

/* The header of a block; the memory itself begins behind it. */
struct HeapBlock {
    HeapBlock *next;            /* 0x00: free: the next free block, in a ring sorted by address; used: the next one of its group */
    HeapBlock *previous;        /* 0x04: only right for used blocks */
    u32 units;                  /* 0x08: length with this header, in units of 128 bytes */
    u16 state;                  /* 0x0C: HeapBlockState */
    u16 group;                  /* 0x0E: used: the number of its group */
    u8 unused_10[0x30];
    char tag[0x20];             /* 0x40: what it is for, cut to 31 characters: "pool", "Lea allocator" */
    const char *function;       /* 0x60: the signature of the function that allocated it */
    u8 unused_64[0x1C];
};

/* sizeof is 0x80: one unit. */

/* The used blocks that were allocated between a push and its pop. */
struct HeapGroup {
    s32 count;                  /* 0x00 */
    HeapBlock *first;           /* 0x04 */
    HeapBlock *last;            /* 0x08 */
    s32 unused_0C;
    char name[0x20];            /* 0x10 */
};

/* sizeof is 0x30. */

extern "C" {

/* Allocates memory, aligned to 128 bytes. `tag` says what it is for, `function` is the signature of the caller; both are only notes
 * in the header of the block. There is no test for a full heap: the notes then go to a place in front of address 0. */
void *MemoryManager_allocate(u32 bytes, const char *tag, const char *function);
/* Nothing happens for 0. */
void MemoryManager_free(void *memory);
/* Changes the length of a block; the contents stay, the address can change. Frees it for a length of 0. */
void *MemoryManager_reallocate(void *memory, u32 bytes);
/* Writes other notes into the header of a block; returns the block. */
void *MemoryManager_setOwner(void *memory, const char *tag, const char *function);

/* One block at the very end of the heap, where it does not cut the free memory into two. It belongs to no group. */
void *MemoryManager_allocateAtEnd(u32 bytes);
void MemoryManager_freeAtEnd(void *memory);

/* Blocks allocated from now on belong to a new group, until it is popped. At most 63 inside each other. */
void MemoryManager_pushGroup(const char *name);
void MemoryManager_popGroup();

/* Bytes of the whole heap, and of its free blocks together. */
s32 MemoryManager_getSize();
s32 MemoryManager_getFreeBytes();
/* The largest number of bytes that can be allocated now, and the same if this block were free as well: so long can
 * MemoryManager_reallocate make it. */
s32 MemoryManager_getLargestFree();
s32 MemoryManager_getLargestFreeAfter(void *memory);
/* 128. */
s32 MemoryManager_getAlignment();

/* These go through the blocks and do nothing with them. Probably they listed them in the versions for the developers. walkUsed is
 * still called when there is not enough memory; nothing calls walkFree. */
void MemoryManager_walkFree();
void MemoryManager_walkUsed();
}

/* Memory for the region of malloc. The name is the original one. */
void *MemoryManager_allocate_dlmalloc(unsigned int bytes);

#endif
