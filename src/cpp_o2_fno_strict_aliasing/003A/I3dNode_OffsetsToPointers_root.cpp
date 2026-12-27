/* matching device: -fno-strict-aliasing for both relative pointer tables */
#include "common.h"

struct Block {
    u8 pad[0x10];
    u32 first, second;
    u32 *table;
    u32 third;
    u32 *other;
    u8 pad24[8];
    u16 count, size;
};

/* Turns the offsets in the data of the root record (matrices, names, node numbers) into addresses when a model file
 * has been loaded. */
extern "C" void I3dNode_OffsetsToPointers_root(Block *p)
{
    if (p->first)
        p->first += (u32)p;
    if (p->second)
        p->second += (u32)p;
    if (p->table)
        p->table = (u32 *)((u32)p->table + (u32)p);
    u32 count = p->count;
    for (u32 i = 0; i < count; ++i) {
        u32 *slot = &p->table[i];
        if (*slot)
            *slot += (u32)p;
    }
    if (p->third)
        p->third += (u32)p;
    if (p->other)
        p->other = (u32 *)((u32)p->other + (u32)p);
    u32 size = p->size;
    for (u32 j = 0; j < size; ++j) {
        u32 *slot = &p->other[j];
        if (*slot)
            *slot += (u32)p;
    }
}
