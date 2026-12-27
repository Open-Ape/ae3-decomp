#include "common.h"

extern void DrawQueueNode_runCallback();

typedef struct Job {
    s32 x0;
    void *x4; /* next */
    s32 x8;
    void *xC; /* callback */
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
} Job;

typedef union JobRef {
    Job *p;
} JobRef;

typedef union Count {
    s32 n;
} Count;

typedef struct Stack {
    u8 pad0[0x18];
    JobRef sp;
} Stack;

typedef struct Sched {
    u8 pad0[0xC];
    JobRef tail;
    Stack *stack;
    u8 pad14[0x10];
    Count count;
} Sched;
extern void DrawQueueNode_linkPacket();



/* The union members give the accesses GCC's "through a union" alias set 0, which keeps retail's store order. */
void DrawQueue_addPacket(Sched *s, s32 a1, s32 a2, s32 a3, s32 a4) {
    Stack *st = s->stack;
    Job *j = st->sp.p;
    j--;
    st->sp.p = j;
    j->x10 = a2;
    j->x14 = a3;
    j->x18 = a4;
    j->xC = DrawQueueNode_linkPacket;
    j->x0 = a1;
    {
        Job *t = s->tail.p;
        j->x8 = 0;
        t->x4 = j;
    }
    *(Job **)&s->tail = j;
    s->count.n++;
}
