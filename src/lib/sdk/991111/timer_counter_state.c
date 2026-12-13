#include "common.h"

int DIntr(void);
int enableInterrupts(void) __asm__("func_0043FBF0");
int setTimerMode(u32) __asm__("func_00440490");
typedef struct Counter {
    struct Counter *next;
    u32 reserved;
    s32 key;
    u32 flags;
    u64 start, accumulated;
} Counter;
typedef struct { u8 reserved[0x10]; int used; Counter *freeList; u32 reserved18; volatile s32 current; } TimerState;
extern TimerState timers __asm__("D_006A2E20");
u64 iGetTimerSystemTime(void);
void removeAlarm(Counter *) __asm__("func_00440A18");
int SetNextComp(u64);

static inline Counter *counterFor(s32 id)
{
    return (Counter *)(((u32)id >> 10) << 6);
}

int StopTimerSystemTime(void)
{
    int intr = DIntr();
    u32 mode = *(volatile u32 *)0x10001010;
    if (!(mode & 0x80)) {
        if (intr)
            enableInterrupts();
        return 0;
    }
    setTimerMode(mode & ~0xc80u);
    if (intr)
        enableInterrupts();
    return 1;
}

u64 iGetTimerCount(s32 id)
{
    Counter *counter = counterFor(id);
    u64 count;
    if (id < 0 || (id & 0x3ff) != counter->key)
        return -1;
    count = counter->accumulated;
    if (counter->flags & 1)
        count += iGetTimerSystemTime() - counter->start;
    return count;
}

int iStopTimerCounter(s32 id)
{
    Counter *counter = counterFor(id);
    u64 now;
    u32 flags;
    if (id < 0 || (id & 0x3ff) != counter->key)
        return 0x80008002u;
    if (timers.current == id)
        return 0x80000010u;
    if (!(counter->flags & 1))
        return 0;
    now = iGetTimerSystemTime();
    counter->accumulated += now - counter->start;
    flags = counter->flags;
    counter->flags = flags & ~1u;
    if (flags & 2) {
        removeAlarm(counter);
        SetNextComp(now);
    }
    return 1;
}

int iFreeTimerCounter(s32 id)
{
    Counter *counter = counterFor(id);
    if (id < 0 || (id & 0x3ff) != counter->key)
        return 0x80008002u;
    if (timers.current == id)
        return 0x80000010u;
    if (counter->flags & 2)
        removeAlarm(counter);
    ((volatile Counter *)counter)->key = 0;
    counter->flags = 0;
    counter->next = timers.freeList;
    timers.freeList = counter;
    --timers.used;
    return 0;
}

u64 SetTimerCount(s32 id, u64 value)
{
    Counter *counter = counterFor(id);
    int intr = DIntr();
    u64 old, now;
    if (id < 0 || (id & 0x3ff) != counter->key || timers.current == id) {
        if (intr)
            enableInterrupts();
        return -1;
    }
    old = counter->accumulated;
    if (counter->flags & 1) {
        now = iGetTimerSystemTime();
        old += now - counter->start;
        counter->start = now;
        counter->accumulated = value;
    } else {
        counter->accumulated = value;
    }
    if (intr)
        enableInterrupts();
    return old;
}
