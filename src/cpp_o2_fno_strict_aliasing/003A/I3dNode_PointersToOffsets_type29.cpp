/* matching device: -O2 -fno-strict-aliasing for instruction selection and scheduling */
#include "common.h"

struct Block {
    u32 first;
    u32 *table;
    u32 count;
};

/* Data of node type 29: turns a field, a table and its entries from addresses into offsets; for turning a model back
 * to file form, never called in this game. */
extern "C" void I3dNode_PointersToOffsets_type29(Block *p)
{
    u32 count = p->count;
    for (u32 i = 0; i < count; ++i) {
        u32 *slot = &p->table[i];
        if (*slot)
            *slot -= (u32)p;
    }
    /* matching device: reload the header after rebasing the table. */
    __asm__ volatile ("" ::: "memory");
    if (p->first)
        p->first -= (u32)p;
    if (p->table)
        p->table = (u32 *)((u32)p->table - (u32)p);
}
