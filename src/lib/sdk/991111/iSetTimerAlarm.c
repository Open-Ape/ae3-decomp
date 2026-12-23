// iSetTimerAlarm (libkernl): takes an alarm record from the free list, allocates a timer counter, installs
// AlarmHandler as its handler and starts it; returns (record << 4) | (counter & 0xFE) | 1, or an error code.
// Prologue (16-byte save slots) matches only EE GCC 2.9-ee-991111 -O2 -G0 (build.compiler old/ee-gcc2.9-991111).
#include "common.h"

typedef struct TimerAlarm {
    struct TimerAlarm *next;
    volatile s32 id;
    void *handler;
    void *common;
} TimerAlarm;

extern TimerAlarm *D_00771280;

s32 iAllocTimerCounter(void);
s32 iSetTimerHandler(s32 id, u64 clock, void *handler, void *common);
s32 iStartTimerCounter(s32 id);
u64 AlarmHandler(s32 id, u64 target, u64 clock, void *common, void *pc);

static inline TimerAlarm *AllocAlarm(void)
{
    TimerAlarm *a = D_00771280;
    if (a != NULL) {
        D_00771280 = a->next;
    }
    return a;
}

static inline void FreeAlarm(TimerAlarm *a)
{
    a->next = D_00771280;
    D_00771280 = a;
    a->id = 0;
}

s32 iSetTimerAlarm(u64 clock, void *handler, void *common)
{
    TimerAlarm *a;
    s32 id;

    if (handler == NULL) {
        return 0x80000016;
    }
    a = AllocAlarm();
    if (a == NULL) {
        return 0x80008005;
    }
    id = iAllocTimerCounter();
    if (id < 0) {
        FreeAlarm(a);
        return id;
    }
    a->handler = handler;
    a->common = common;
    a->id = id;
    iSetTimerHandler(id, clock, AlarmHandler, a);
    iStartTimerCounter(id);
    return ((u32)a << 4) | (id & 0xFE) | 1;
}
