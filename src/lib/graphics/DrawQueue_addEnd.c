#include "common.h"

/*
 * Push a call step onto the packet chain: take a 16-byte node from the work area's downward-growing node stack
 * (pool + 0x18), make it call DrawQueueNode_end with `arg`, link it after the current tail and count it.
 * Node: +0 arg, +4 next, +8 DMA address (0 = no packet), +0xC step function.
 * The fields are reached through raw offsets with these access types: the retail store order depends on which
 * accesses the compiler treats as possibly aliasing, and a struct layout gives a different order.
 */
#define FIELD(p, off, T) (*(T *)((u8 *)(p) + (off)))

s32 DrawQueueNode_end(void);

void DrawQueue_addEnd(u8 *list, s32 arg) {
    u8 *pool = FIELD(list, 0x10, u8 *);
    u8 *n;

    n = (u8 *)FIELD(pool, 0x18, s32);
    n -= 16;
    FIELD(pool, 0x18, s32) = (s32)n;
    FIELD(n, 0xC, void *) = (void *)DrawQueueNode_end;
    FIELD(n, 0x0, s32) = arg;
    FIELD(n, 0x8, u8 *) = 0;
    FIELD(FIELD(list, 0xC, void *), 0x4, s32) = (s32)n;
    FIELD(list, 0xC, void *) = n;
    FIELD(list, 0x24, s32)++;
}
