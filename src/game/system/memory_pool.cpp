/*
 * Pools of elements of the same size (see the header): first the blocks of a pool, then the pool.
 */
#include "game/system/memory_pool.h"
#include "game/system/memory_manager.h"

extern "C" void MemBlock_linkFree(MemBlock *self);

MemBlock::MemBlock(unsigned int elementSize, unsigned int count, MemBlock *next, MemoryPool::UsingHeap heap)
{
    this->elementSize = elementSize;
    this->count = count;
    this->heap = heap;
    switch (heap) {
    case MemoryPool::HEAP_NEW:
    default:
        elements = new u8[elementSize * count];
        break;
    case MemoryPool::HEAP_MEMORY_MANAGER:
        elements = (u8 *)MemoryManager_allocate(elementSize * count, "pool", __PRETTY_FUNCTION__);
        break;
    }
    this->next = next;
    MemBlock_linkFree(this);
}

MemBlock::~MemBlock()
{
    switch (heap) {
    case MemoryPool::HEAP_NEW:
    default:
        delete[] elements;
        break;
    case MemoryPool::HEAP_MEMORY_MANAGER:
        MemoryManager_free(elements);
        break;
    }
}

extern "C" {

void MemBlock_construct(MemBlock *self, u32 elementSize, u32 count, MemBlock *next, MemoryPool::UsingHeap heap);
void MemBlock_destruct(MemBlock *self);
void *_Znwj(u32 bytes);
void _ZdlPv(void *memory);

/* Empty, and nothing calls it. */
void MemBlock_unused()
{
}

/* Makes the list of free elements: all of them, in their order in the memory. */
void MemBlock_linkFree(MemBlock *self)
{
    self->free = self->elements;
    u8 *element = self->elements;
    u8 *next = element;
    for (u32 i = 0; i < self->count - 1; i++) {
        next += self->elementSize;
        *(u8 **)element = next;
        element = next;
    }
    *(u8 **)element = 0;
}

/* Takes the first free element; 0 if all are in use. */
void *MemBlock_allocate(MemBlock *self)
{
    void **element = (void **)self->free;
    if (!element)
        return 0;
    self->free = *element;
    return element;
}

void MemBlock_free(MemBlock *self, void *element)
{
    void *next = self->free;
    self->free = element;
    *(void **)element = next;
}

static inline void construct(MemoryPool *self, u32 elementSize, u32 count, MemoryPool::UsingHeap heap)
{
    self->heap = heap;
    self->elementSize = elementSize;
    self->count = count;
    self->blocks = 0;
}

void MemoryPool_construct_base(MemoryPool *self, u32 elementSize, u32 count, MemoryPool::UsingHeap heap)
{
    construct(self, elementSize, count, heap);
}

void MemoryPool_construct(MemoryPool *self, u32 elementSize, u32 count, MemoryPool::UsingHeap heap)
{
    construct(self, elementSize, count, heap);
}

void MemoryPool_destruct_base(MemoryPool *self)
{
    MemoryPool_deleteBlocks(self);
}

void MemoryPool_destruct(MemoryPool *self)
{
    MemoryPool_deleteBlocks(self);
}

void MemoryPool_deleteBlocks(MemoryPool *self)
{
    for (MemBlock *next, *block = self->blocks; block != 0; block = next) {
        next = block->next;
        delete block;
    }
    self->blocks = 0;
}

void *MemoryPool_allocate(MemoryPool *self)
{
    MemBlock *block;
    for (block = self->blocks; block != 0; block = block->next) {
        void *element = MemBlock_allocate(block);
        if (element)
            return element;
    }
    self->blocks = new MemBlock(self->elementSize, self->count, self->blocks, self->heap);
    return MemBlock_allocate(self->blocks);
}

void MemoryPool_free(MemoryPool *self, void *element)
{
    for (MemBlock *block = self->blocks; block != 0; block = block->next) {
        u32 begin = (u32)block->elements;
        u32 end = begin + self->elementSize * self->count;
        if ((u32)element >= begin && (u32)element < end) {
            MemBlock_free(block, element);
            return;
        }
    }
}
}
