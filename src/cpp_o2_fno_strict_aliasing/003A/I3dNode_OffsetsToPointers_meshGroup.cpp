/* matching device: -fno-strict-aliasing for the relocated table loads */
#include "common.h"

struct Block {
    u32 first;
    u32 *table;
    u32 last;
    u8 pad[2];
    u8 count;
};

/* Node type 77 (a group of meshes with one material): turns two fields, a table and its entries from offsets into
 * addresses when a model file is loaded. */
extern "C" void I3dNode_OffsetsToPointers_meshGroup(Block *p)
{
    if (p->first)
        p->first += (u32)p;
    if (p->table)
        p->table = (u32 *)((u32)p->table + (u32)p);
    u32 count = p->count;
    for (u32 i = 0; i < count; ++i) {
        u32 *slot = &p->table[i];
        if (*slot)
            *slot += (u32)p;
    }
    if (p->last)
        p->last += (u32)p;
}
