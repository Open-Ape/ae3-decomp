#include "common.h"

typedef struct Counter {
    struct Counter *next;
    s32 f4;
    volatile u32 id;
    s32 fC;
    s32 f10;
    s32 f14;
    u64 f18;
    s32 f20;
    s32 f24;
    void *f28;
} Counter;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    volatile s32 serial;
    volatile s32 used;
    Counter *free;
} TimerState;

extern TimerState g_Timer;

s32 iAllocTimerCounter(void) {
    TimerState *t = &g_Timer;
    Counter *c = t->free;

    if (c == 0) {
        return 0x80008005;
    }
    t->used++;
    t->free = c->next;
    c->f28 = 0;
    c->fC = 0;
    c->f18 = 0;
    t->serial++;
    c->id = ((t->serial << 1) & 0x3FE) | 1;
    return ((u32)c << 4) | c->id;
}
