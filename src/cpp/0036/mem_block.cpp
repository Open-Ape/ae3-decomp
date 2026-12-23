// MemBlock::MemBlock(unsigned int, unsigned int, MemBlock*, MemoryPool::UsingHeap) (name from the game's own debug text
// at 0x00715748): one block of a memory pool, cut into elements of the same size. Both copies of the constructor and
// of the destructor come from here. The names of the members and of the two heaps are guesses.
#include "common.h"

class MemoryPool {
public:
    enum UsingHeap { HEAP_NEW, HEAP_GAME };
};

class MemBlock {
public:
    MemBlock(unsigned int size, unsigned int count, MemBlock *next, MemoryPool::UsingHeap heap);
    ~MemBlock();

    MemoryPool::UsingHeap heap;
    u32 size, count; /* bytes of one element, number of elements */
    void *free;      /* first free element; it begins with the address of the next one */
    u8 *data;
    MemBlock *next;
};

extern "C" {
extern const char D_00715748[]; /* "MemBlock::MemBlock(unsigned int, unsigned int, MemBlock*, MemoryPool::UsingHeap)" */
extern const char D_007157A0[]; /* "pool" */
void *func_0036EDAC(u32 size, const char *name, const char *function);
void func_0036EDE8(void *);
void func_0036F0C4(MemBlock *); /* links all elements into the list of the free ones */
}

MemBlock::MemBlock(unsigned int size, unsigned int count, MemBlock *next, MemoryPool::UsingHeap heap)
{
    this->size = size;
    this->count = count;
    this->heap = heap;
    switch (heap) {
    case MemoryPool::HEAP_NEW:
    default:
        data = new u8[size * count];
        break;
    case MemoryPool::HEAP_GAME:
        data = (u8 *)func_0036EDAC(size * count, D_007157A0, D_00715748);
        break;
    }
    this->next = next;
    func_0036F0C4(this);
}

MemBlock::~MemBlock()
{
    switch (heap) {
    case MemoryPool::HEAP_NEW:
    default:
        delete[] data;
        break;
    case MemoryPool::HEAP_GAME:
        func_0036EDE8(data);
        break;
    }
}

/* An empty function. It stands behind the destructor, and nothing calls it. */
extern "C" void func_0036F0BC() {}
