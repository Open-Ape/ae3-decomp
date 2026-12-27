#include "common.h"

/* The node's first four words hold the sort key, next node, DMA address and callback. */
enum {
    NODE_KEY, NODE_NEXT, NODE_DMA, NODE_CALLBACK, NODE_SLOT, NODE_ADDRESS, NODE_NEXT_ADDRESS, NODE_TAIL
};
enum {
    QUEUE_TAIL = 3, QUEUE_ARENA = 4, QUEUE_CURRENT = 8, QUEUE_COUNT = 9,
    ARENA_CURSOR = 5, ARENA_TOP = 6
};

extern s32 DrawQueueNode_linkSetupCall(void *work, void *node);
extern s32 DrawQueueNode_linkPacketWithSetup(void *work, void *node);
extern s32 DrawQueueNode_linkPacket(void *work, void *node);

static inline u32 *reserve_node(u32 *arena, u32 bytes)
{
    u32 top = arena[ARENA_TOP];
    top -= bytes;
    arena[ARENA_TOP] = top;
    return (u32 *)top;
}

/* Keep the tail update and count increment in queue order. */
static inline void advance_tail(volatile u32 *queue, u32 *node)
{
    queue[QUEUE_TAIL] = (u32)node;
    queue[QUEUE_COUNT]++;
}

u32 DrawQueue_beginUnalignedPlainPacket(u32 *queue, u32 key)
{
    u32 *arena = (u32 *)queue[QUEUE_ARENA];
    u32 *node = reserve_node(arena, 16);
    queue[QUEUE_CURRENT] = (u32)node;
    u32 cursor = arena[ARENA_CURSOR];
    u32 *previous = (u32 *)queue[QUEUE_TAIL];
    node[NODE_KEY] = key;
    previous[NODE_NEXT] = (u32)node;
    node[NODE_DMA] = cursor;
    advance_tail(queue, node);
    return cursor;
}

u32 DrawQueue_beginPacketWithSetup(u32 *queue, u32 key, s32 slot, u32 address)
{
    u32 *arena = (u32 *)queue[QUEUE_ARENA];
    u32 *node = reserve_node(arena, 32);
    queue[QUEUE_CURRENT] = (u32)node;
    u32 cursor = arena[ARENA_CURSOR];
    cursor += 127;
    cursor &= ~127U;
    cursor <<= 4;
    cursor >>= 4;
    node[NODE_SLOT] = slot;
    node[NODE_ADDRESS] = address;
    node[NODE_NEXT_ADDRESS] = cursor;
    node[NODE_CALLBACK] = (u32)DrawQueueNode_linkPacketWithSetup;
    node[NODE_KEY] = key;
    node[NODE_DMA] = 0;
    u32 *previous = (u32 *)queue[QUEUE_TAIL];
    previous[NODE_NEXT] = (u32)node;
    advance_tail(queue, node);
    return cursor;
}

u32 DrawQueue_beginUnalignedPacket(u32 *queue, u32 key, s32 slot)
{
    u32 *arena = (u32 *)queue[QUEUE_ARENA];
    u32 *node = reserve_node(arena, 32);
    queue[QUEUE_CURRENT] = (u32)node;
    u32 cursor = arena[ARENA_CURSOR];
    node[NODE_SLOT] = slot;
    ((volatile u32 *)node)[NODE_ADDRESS] = cursor;
    node[NODE_CALLBACK] = (u32)DrawQueueNode_linkPacket;
    node[NODE_KEY] = key;
    u32 *previous = (u32 *)queue[QUEUE_TAIL];
    ((volatile u32 *)node)[NODE_DMA] = 0;
    previous[NODE_NEXT] = (u32)node;
    advance_tail(queue, node);
    return cursor;
}

void DrawQueue_addSetupCall(u32 *queue, u32 key, s32 slot, u32 address)
{
    u32 *arena = (u32 *)queue[QUEUE_ARENA];
    u32 *node = reserve_node(arena, 32);
    node[NODE_SLOT] = slot;
    node[NODE_ADDRESS] = address;
    node[NODE_CALLBACK] = (u32)DrawQueueNode_linkSetupCall;
    node[NODE_KEY] = key;
    u32 *previous = (u32 *)queue[QUEUE_TAIL];
    node[NODE_DMA] = 0;
    previous[NODE_NEXT] = (u32)node;
    advance_tail(queue, node);
}

void DrawQueue_addPacketWithSetup(u32 *queue, u32 key, s32 slot, u32 address, u32 next, u32 tail)
{
    u32 *arena = (u32 *)queue[QUEUE_ARENA];
    u32 *node = reserve_node(arena, 32);
    node[NODE_SLOT] = slot;
    node[NODE_ADDRESS] = address;
    node[NODE_NEXT_ADDRESS] = next;
    node[NODE_TAIL] = tail;
    node[NODE_CALLBACK] = (u32)DrawQueueNode_linkPacketWithSetup;
    node[NODE_KEY] = key;
    u32 *previous = (u32 *)queue[QUEUE_TAIL];
    node[NODE_DMA] = 0;
    previous[NODE_NEXT] = (u32)node;
    advance_tail(queue, node);
}
