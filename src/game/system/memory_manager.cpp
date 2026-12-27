/*
 * The memory manager: the big heap of the game (see the header). First the heap itself, a "first fit" allocator like the one
 * in the book of Kernighan and Ritchie, then the functions MemoryManager_... that the rest of the game calls.
 *
 * The functions that allocate, free or go through the blocks switch the interrupts off while they work, so that no other thread
 * finds the lists half changed.
 */
#include "game/system/memory_manager.h"

#define UNIT sizeof(HeapBlock)

extern "C" {
/* The linker's addresses: where the program is loaded, its length, and the end of the memory for the heap. */
extern u8 D_10000[], D_77390F[], D_1FA0000[];

extern u8 heap_ready;               /* heap_init has run */
extern u32 heap_begin, heap_size;   /* address and bytes, as heap_init found them */
extern HeapBlock *heap_freeStart;   /* the empty first block; it is always in the ring of free blocks */
extern HeapBlock *heap_freeSearch;  /* where the search in the ring begins: always heap_freeStart again */
extern u8 *heap_firstBlock;         /* the same as heap_freeStart; nothing reads it */
extern void *heap_lastEnd;          /* behind the last block; nothing reads it */
extern HeapBlock *heap_blockAtEnd;  /* the block of heap_allocateAtEnd, 0: none; nothing reads it */
extern HeapGroup heap_groups[64];
extern s32 heap_group;              /* the current group; group 0 has no name */
extern s32 heap_allocations, heap_frees;    /* counted since the start; nothing reads them */

s32 DIntr();                        /* switches the interrupts off, returns whether they were on */
s32 EIntr();
/* A length that is not the type of the C library keeps the compiler from copying in place. */
void *memcpy(void *to, const void *from, s32 bytes);
void *memset(void *to, s32 value, u32 bytes);

void heap_create(u8 *memory, s32 bytes);
void *heap_allocate(u32 bytes);
void heap_free(void *memory);
void heap_walkUsed();

/* Empty. Its only caller is FortuneScene_end, which gives back the texts of the mode "Fortune". */
void heap_doNothing()
{
}

/* Gives the memory behind the program to the heap, from the next address that can be divided by 4096. */
void heap_init()
{
    u32 begin = ((u32)D_10000 + (u32)D_77390F) & ~0xFFF;
    heap_begin = begin;
    u32 bytes = (u32)D_1FA0000 - begin;
    heap_size = bytes;
    heap_create((u8 *)begin, bytes);
}

void heap_pushGroup(const char *name)
{
    heap_group++;
    memcpy(heap_groups[heap_group].name, name, 0x20);
    heap_groups[heap_group].name[0x1F] = 0;
}

/* The loop is what is left of a list of the blocks that the group did not free. The blocks stay as they are. */
void heap_popGroup()
{
    HeapGroup *group = &heap_groups[heap_group];
    if (group->count != 0) {
        HeapBlock *block = group->first;
        do {
            block = block->next;
        } while (block == group->last);
    }
    heap_group -= 1;
}

/* Notes in the header of a block what it is for and who allocated it. */
void heap_setOwner(void *memory, const char *tag, const char *function)
{
    HeapBlock *block = (HeapBlock *)memory - 1;
    if (function != 0)
        ((HeapBlock *)memory)[-1].function = function;
    else
        ((HeapBlock *)memory)[-1].function = "";
    if (function != 0)
        memcpy(block->tag, tag, 0x1F);
    else
        memcpy(block->tag, "", 0x1F);
}

/* Enters a used block at the end of the current group. */
void heap_addToGroup(HeapBlock *block)
{
    HeapGroup *group = &heap_groups[heap_group];

    if (group->count == 0) {
        group->first = block;
        group->last = block;
        block->previous = 0;
        block->next = 0;
    } else {
        block->previous = group->last;
        block->next = 0;
        group->last->next = block;
        group->last = block;
    }
    group->count++;
    block->group = heap_group;
}

void heap_removeFromGroup(HeapBlock *block)
{
    HeapGroup *group = &heap_groups[block->group];

    if (--group->count == 0) {
        group->first = 0;
        group->last = 0;
        return;
    }
    if (block->previous != 0)
        block->previous->next = block->next;
    else
        group->first = block->next;
    if (block->next != 0)
        block->next->previous = block->previous;
    else
        group->last = block->previous;
}

/* Begins with a ring of two free blocks: an empty one, which stays there for ever, and one with all the memory. */
void heap_create(u8 *memory, s32 bytes)
{
    HeapBlock *start = (HeapBlock *)(((u32)memory + (UNIT - 1)) & ~(UNIT - 1));
    HeapBlock *all = start + 1;
    s32 units = (memory + bytes - (u8 *)all) / (s32)UNIT;

    heap_freeStart = start;
    start[0].next = all;
    start[0].previous = 0;
    start[0].units = 0;
    start[0].state = HEAP_BLOCK_FREE;
    start[0].group = 0;
    heap_freeSearch = all;
    start[1].state = HEAP_BLOCK_FREE;
    start[1].next = start;
    start[1].previous = 0;
    start[1].group = 0;
    start[1].units = units;
    heap_firstBlock = (u8 *)start;
    heap_lastEnd = &all[units];
    memset(heap_groups, 0, sizeof(heap_groups));
    heap_freeSearch = heap_freeStart;
    heap_group = 0;
    heap_allocations = 0;
    heap_frees = 0;
}

/* Takes the first free block that is long enough, or cuts its front part off. */
void *heap_allocate(u32 bytes)
{
    s32 enabled = DIntr();
    u32 units = ((bytes + (UNIT - 1)) >> 7) + 1;
    HeapBlock *previous = heap_freeSearch;
    HeapBlock *block = previous->next;

    for (;;) {
        if (block->units < units) {
            if (block == heap_freeSearch) {     /* once around */
                if (enabled)
                    EIntr();
                MemoryManager_walkUsed();
                return 0;
            }
        } else {
            if (block->units == units) {
                if (previous != block)
                    previous->next = block->next;
            } else {
                HeapBlock *rest = block + units;
                *rest = *block;
                previous->next = rest;
                rest->units = block->units - units;
                block->units = units;
            }
            block->state = HEAP_BLOCK_USED;
            heap_addToGroup(block);
            heap_freeSearch = heap_freeStart;
            heap_allocations++;
            if (enabled)
                EIntr();
            return block + 1;
        }
        previous = block;
        block = block->next;
    }
}

/* The free block behind which this one belongs in the ring: the ring is sorted by address, and its end is where the
 * addresses begin again. */
static inline HeapBlock *freeBlockBefore(HeapBlock *block)
{
    HeapBlock *before;
    for (before = heap_freeSearch; !(before < block && block < before->next); before = before->next)
        if (before >= before->next && (before < block || block < before->next))
            break;
    return before;
}

/* Changes the length of a block. The part that is too much goes back to the free blocks; what is missing is taken from the
 * free block right behind it, and if that is not possible, the contents move to a new block. */
void *heap_reallocate(void *memory, u32 bytes)
{
    s32 enabled = DIntr();
    HeapBlock *block = (HeapBlock *)memory - 1;
    HeapBlock *rest, *behind;
    u32 units, together, restUnits;
    void *moved;

    if (!block) {
        if (enabled)
            EIntr();
        return 0;
    }
    if (bytes == 0) {
        if (enabled)
            EIntr();
        heap_free(memory);
        return 0;
    }
    units = ((bytes + (UNIT - 1)) >> 7) + 1;
    if (((HeapBlock *)memory)[-1].units != units) {
        if (units < ((HeapBlock *)memory)[-1].units) {
            rest = block + units;
            rest->units = ((HeapBlock *)memory)[-1].units - units;
            ((HeapBlock *)memory)[-1].units = units;
            rest->state = HEAP_BLOCK_FREE;
            HeapBlock *before = freeBlockBefore(rest);
            if (rest + rest->units == before->next) {
                rest->units += before->next->units;
                rest->next = before->next->next;
                rest->previous = before->next->previous;
            } else
                rest->next = before->next;
            before->next = rest;
            heap_freeSearch = heap_freeStart;
        } else {
            HeapBlock *before = freeBlockBefore(block);
            behind = block + block->units;
            if (behind != before->next)
                goto move;
            together = block->units + behind->units;
            if (together == units) {
                block->units = units;
                before->next = behind->next;
            } else if (units < together) {
                restUnits = together - units;
                block->units = units;
                rest = block + units;
                *rest = *behind;
                before->next = rest;
                rest->units = restUnits;
            } else {
            move:
                moved = heap_allocate(bytes);
                memcpy(moved, memory, block->units * UNIT - UNIT);
                heap_setOwner(moved, block->tag, block->function);
                heap_free(memory);
                memory = moved;
            }
        }
        heap_freeSearch = heap_freeStart;
    }
    if (enabled)
        EIntr();
    return memory;
}

/* Cuts the end off the last free block, which is the end of the heap as long as nobody has filled it up. */
void *heap_allocateAtEnd(u32 bytes)
{
    s32 enabled = DIntr();
    u32 units = ((bytes + (UNIT - 1)) >> 7) + 1;
    HeapBlock *block = heap_freeSearch->next;
    while (block->next != heap_freeStart)
        block = block->next;
    if (block->units < units) {
        heap_blockAtEnd = 0;
        if (enabled)
            EIntr();
        return 0;
    }
    block->units -= units;
    block += block->units;
    block->units = units;
    block->state = HEAP_BLOCK_USED;
    heap_blockAtEnd = block;
    if (enabled)
        EIntr();
    return block + 1;
}

/* Joins the block with the last free block again, or makes it the last one. */
void heap_freeAtEnd(void *memory)
{
    s32 enabled = DIntr();
    HeapBlock *block = (HeapBlock *)memory - 1;
    HeapBlock *last;

    heap_blockAtEnd = 0;
    last = heap_freeSearch->next;
    while (last->next != heap_freeStart)
        last = last->next;
    if (last + last->units == block) {
        last->units += block->units;
    } else {
        last->next = block;
        block->next = heap_freeStart;
        block->previous = last;
        block->state = HEAP_BLOCK_FREE;
    }
    if (enabled)
        EIntr();
}

/* Puts a block back into the ring and joins it with the free blocks right behind and right in front of it. */
void heap_free(void *memory)
{
    s32 enabled = DIntr();
    HeapBlock *block = (HeapBlock *)memory - 1;
    HeapBlock *before;

    if (memory) {
        ((HeapBlock *)memory)[-1].state = HEAP_BLOCK_FREE;
        heap_removeFromGroup(block);
        before = freeBlockBefore(block);
        if (block + block->units == before->next) {
            block->units += before->next->units;
            block->next = before->next->next;
        } else
            block->next = before->next;
        if (before + before->units == block) {
            before->units += block->units;
            before->next = block->next;
        } else
            before->next = block;
        heap_freeSearch = heap_freeStart;
        heap_frees++;
    }
    if (enabled)
        EIntr();
}

/* Goes through all used blocks, then through all free ones. Nothing calls it. */
void heap_walkAll()
{
    HeapBlock *block;
    s32 enabled = DIntr();
    for (s32 i = 0; i < 64; i++) {
        HeapGroup *group = &heap_groups[i];
        if (group->count != 0) {
            for (block = group->first; block != 0; block = block->next) {
            }
        }
    }
    for (block = heap_freeStart->next; block != heap_freeStart; block = block->next) {
    }
    if (enabled)
        EIntr();
}

/* Frees everything. Nothing calls it. */
void heap_freeAll()
{
    s32 enabled = DIntr();
    for (s32 i = 0; i < 64; i++) {
        HeapGroup *group = &heap_groups[i];
        if (group->count != 0) {
            HeapBlock *block;
            while ((block = group->first) != 0)
                heap_free(block + 1);
        }
    }
    if (enabled)
        EIntr();
}

void heap_walkFree()
{
    s32 enabled = DIntr();
    HeapBlock *start = heap_freeStart;
    HeapBlock *block = start->next;
    while (block != start) {
        block = block->next;
        start = heap_freeStart;
    }
    if (enabled)
        EIntr();
}

void heap_walkUsed()
{
    s32 enabled = DIntr();
    for (s32 i = 0; i < 64; i++) {
        HeapGroup *group = &heap_groups[i];
        if (group->count != 0) {
            for (HeapBlock *block = group->first; block != 0; block = block->next) {
            }
        }
    }
    if (enabled)
        EIntr();
}

/* The headers of the free blocks count as free, too. */
s32 heap_getFreeBytes()
{
    s32 units = 0;
    s32 enabled = DIntr();
    for (HeapBlock *block = heap_freeStart->next; block != heap_freeStart; block = block->next)
        units += block->units;
    if (enabled)
        EIntr();
    return units << 7;
}

/* What can be allocated in one piece: the largest free block without its header. */
s32 heap_getLargestFree()
{
    u32 largest = 0;
    s32 enabled = DIntr();
    HeapBlock *first = heap_freeStart->next;
    if (first != heap_freeStart) {
        HeapBlock *block = first;
        do {
            u32 units = block->units;
            block = block->next;
            largest = (largest < units) ? units : largest;
        } while (block != heap_freeStart);
    }
    if (enabled)
        EIntr();
    s32 bytes = 0;
    if (largest != 0)
        bytes = (largest << 7) - UNIT;
    return bytes;
}

/* The same if `memory` were free. The file reader asks this before it makes the block of a packed file long enough for the unpacked
 * one. Only a free block behind it is counted with it, not one in front of it. */
s32 heap_getLargestFreeAfter(void *memory)
{
    s32 enabled = DIntr();
    HeapBlock *block = (HeapBlock *)memory - 1;
    HeapBlock *before;
    for (before = heap_freeSearch; !(block > before && block < before->next); before = before->next)
        if (before >= before->next && (block > before || block < before->next))
            break;

    /* matching device: keep the length in t4 while the length with the block behind it is made. */
    register s32 units asm("t4") = block->units;
    s32 together = units;
    if (block + units == before->next)
        together += before->next->units;

    if (enabled)
        EIntr();
    together = (together << 7) - (s32)UNIT;
    s32 largest = heap_getLargestFree();
    return largest < together ? together : largest;
}

/* The heap begins with the first allocation: constructors of global objects allocate before main. */
void *heap_initAndAllocate(u32 bytes)
{
    if (!heap_ready) {
        heap_init();
        heap_ready = 1;
    }
    return heap_allocate(bytes);
}

void *MemoryManager_allocate(u32 bytes, const char *tag, const char *function)
{
    return MemoryManager_setOwner(heap_initAndAllocate(bytes), tag, function);
}

void MemoryManager_free(void *memory)
{
    heap_free(memory);
}

void MemoryManager_pushGroup(const char *name)
{
    heap_pushGroup(name);
}

void MemoryManager_popGroup()
{
    heap_popGroup();
}

void MemoryManager_walkFree()
{
    heap_walkFree();
}

/* heap_allocate calls it when nothing is left: probably it showed the developers who had taken it all. */
void MemoryManager_walkUsed()
{
    heap_walkUsed();
}

void *MemoryManager_setOwner(void *memory, const char *tag, const char *function)
{
    heap_setOwner(memory, tag, function);
    return memory;
}

void *MemoryManager_reallocate(void *memory, u32 bytes)
{
    return heap_reallocate(memory, bytes);
}

s32 MemoryManager_getSize()
{
    return heap_size;
}

void *MemoryManager_allocateAtEnd(u32 bytes)
{
    return heap_allocateAtEnd(bytes);
}

void MemoryManager_freeAtEnd(void *memory)
{
    heap_freeAtEnd(memory);
}

s32 MemoryManager_getFreeBytes()
{
    return heap_getFreeBytes();
}

s32 MemoryManager_getLargestFree()
{
    return heap_getLargestFree();
}

s32 MemoryManager_getLargestFreeAfter(void *memory)
{
    return heap_getLargestFreeAfter(memory);
}

s32 MemoryManager_getAlignment()
{
    return UNIT;
}
}

void *MemoryManager_allocate_dlmalloc(unsigned int bytes)
{
    return MemoryManager_allocate(bytes, "Lea allocator", __PRETTY_FUNCTION__);
}
