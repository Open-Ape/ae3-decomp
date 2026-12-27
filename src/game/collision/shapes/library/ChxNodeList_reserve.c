/* std::vector<ChxNode, ChxNodeAlloc<ChxNode> >::reserve of the library: makes room for count nodes, if there is less. */
#include "common.h"

typedef struct {
    u8 fields[0x90];        /* shapes.h */
} ChxNode;

typedef struct {
    s32 allocator;
    ChxNode *first, *last, *limit;
} ChxNodeList;

extern char D_006EA5D0[];   /* "ChxNode" */
extern char D_006EA588[];   /* the signature of ChxNodeAlloc::allocate */
ChxNode *MemoryManager_allocate(u32 size, void *tag, void *signature);
void MemoryManager_free(ChxNode *memory);
void ChxNodeList_copyTo(ChxNode *first, ChxNode *last, ChxNode *to, s32);

void ChxNodeList_reserve(ChxNodeList *self, u32 count)
{
    if ((u32)(self->limit - self->first) < count) {
        ChxNode *old = self->first;
        ChxNode *end = self->last;
        s32 size = end - old;
        ChxNode *memory = MemoryManager_allocate(count * sizeof(ChxNode), D_006EA5D0, D_006EA588);
        ChxNode *node;
        ChxNode *last;
        ChxNodeList_copyTo(old, end, memory, 0);
        node = self->first;
        last = self->last;
        for (; node != last; node++) {      /* the destructors: nothing */
        }
        node = self->first;
        if (node != 0)
            MemoryManager_free(node);
        self->first = memory;
        self->last = memory + size;
        self->limit = memory + count;
    }
}
