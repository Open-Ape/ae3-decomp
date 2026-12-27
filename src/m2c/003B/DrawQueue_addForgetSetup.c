#include "common.h"

extern s32 DrawQueueNode_linkSubQueue(s32, void *);

typedef struct Node {
    s32 a;
    s32 next;
    s32 c;
    s32 fn;
    s32 e;
    s32 pad[3];
} Node;

typedef struct Pool {
    u8 pad0[0x18];
    s32 top;
} Pool;

typedef struct Q {
    u8 pad0[0xC];
    volatile s32 tail;
    Pool *pool;
    u8 pad14[0x10];
    volatile s32 count;
} Q;
extern s32 DrawQueueNode_forgetSetup(s32, void *);



/* Adds a node that makes the queue forget the setup packet of a slot at this place in the order. No caller in the game. */
void DrawQueue_addForgetSetup(Q *q, s32 a1, s32 a2) {
    Pool *pool = q->pool;
    Node *n;
    n = (Node *)pool->top;
    n--;
    pool->top = (s32)n;
    n->e = a2;
    n->a = a1;
    n->fn = (s32)DrawQueueNode_forgetSetup;
    n->c = 0;
    ((Node *)q->tail)->next = (s32)n;
    q->tail = (s32)n;
    q->count++;
}
