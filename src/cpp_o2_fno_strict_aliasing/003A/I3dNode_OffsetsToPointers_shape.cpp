/* matching device: -fno-strict-aliasing for the relocated table loads */
#include "common.h"

struct Block {
    u32 *table;
    u16 count;
};

/* Node type 45 (a shape): turns a table and its entries from offsets into addresses when a model file is loaded. */
extern "C" void I3dNode_OffsetsToPointers_shape(Block *p)
{
    if (p->table)
        p->table = (u32 *)((u32)p->table + (u32)p);
    u32 count = p->count;
    for (u32 i = 0; i < count; ++i) {
        u32 *slot = &p->table[i];
        if (*slot)
            *slot += (u32)p;
    }
}
