#include "common.h"

/* matching device: disable both scheduling passes to retain queue update order. */
/* The node's first four words hold the sort key, next node, DMA address and callback. */
enum {
    NODE_KEY, NODE_NEXT, NODE_DMA
};
enum {
    QUEUE_TAIL = 3, QUEUE_ARENA = 4, QUEUE_CURRENT = 8, QUEUE_COUNT = 9,
    ARENA_CURSOR = 5, ARENA_TOP = 6
};

static inline u32 *reserve_node(u32 *arena, u32 bytes)
{
    u32 top = arena[ARENA_TOP];
    top -= bytes;
    arena[ARENA_TOP] = top;
    return (u32 *)top;
}

u32 DrawQueue_beginPlainPacket(u32 *queue, u32 key)
{
    u32 *arena = (u32 *)queue[QUEUE_ARENA];
    u32 *node = reserve_node(arena, 16);
    queue[QUEUE_CURRENT] = (u32)node;

    u32 *previous = (u32 *)queue[QUEUE_TAIL];
    /* matching device: keep the address in the return register. */
    register u32 cursor asm("v0") = arena[ARENA_CURSOR];
    u32 mask = ~127U;
    /* matching device: materialize the alignment mask before the key store. */
    asm("" : "+r"(mask));
    node[NODE_KEY] = key;

    cursor += 127;
    previous[NODE_NEXT] = (u32)node;
    cursor &= mask;
    queue[QUEUE_TAIL] = (u32)node;
    cursor = cursor << 4 >> 4;

    node[NODE_DMA] = cursor;
    queue[QUEUE_COUNT]++;
    return cursor;
}
