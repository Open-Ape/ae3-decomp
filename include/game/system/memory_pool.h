#ifndef GAME_SYSTEM_MEMORY_POOL_H
#define GAME_SYSTEM_MEMORY_POOL_H

#include "common.h"

class MemBlock;

/*
 * Memory for many objects of the same size (nodes of trees and lists, small parts of models). A pool gets it in blocks of
 * `count` elements and hands out single elements. Taking and giving back an element costs a few steps, and the heap does
 * not fall to pieces. A pool only grows: its blocks are freed together when it ends.
 *
 * The names MemoryPool, UsingHeap and MemBlock are original (a signature in the executable).
 */
class MemoryPool {
public:
    /* Where a pool gets its blocks from. */
    enum UsingHeap {
        HEAP_NEW,               /* operator new */
        HEAP_MEMORY_MANAGER     /* MemoryManager_allocate */
    };

    u32 elementSize;            /* 0x00: bytes; at least 4, because a free element holds the address of the next one */
    u32 count;                  /* 0x04: elements in each block */
    MemBlock *blocks;           /* 0x08: the newest one first; 0 until the first element is taken */
    UsingHeap heap;             /* 0x0C */
};

/* sizeof is 0x10. */

/* One block of a pool. */
class MemBlock {
public:
    MemBlock(unsigned int elementSize, unsigned int count, MemBlock *next, MemoryPool::UsingHeap heap);
    ~MemBlock();

    MemoryPool::UsingHeap heap; /* 0x00 */
    u32 elementSize;            /* 0x04 */
    u32 count;                  /* 0x08 */
    void *free;                 /* 0x0C: the first free element; it begins with the address of the next one, the last one with 0 */
    u8 *elements;               /* 0x10 */
    MemBlock *next;             /* 0x14 */
};

/* sizeof is 0x18. */

extern "C" {
void MemoryPool_construct(MemoryPool *self, u32 elementSize, u32 count, MemoryPool::UsingHeap heap);
void MemoryPool_destruct(MemoryPool *self);
/* Frees all blocks, and with them all elements. The pool can be used again. */
void MemoryPool_deleteBlocks(MemoryPool *self);
/* Takes an element; its contents are not set. Gets one more block if all elements are in use. */
void *MemoryPool_allocate(MemoryPool *self);
/* Gives an element back. Nothing happens if it is not from this pool. */
void MemoryPool_free(MemoryPool *self, void *element);
}

#endif
