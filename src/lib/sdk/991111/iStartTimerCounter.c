#include "common.h"

typedef struct Counter {
    s32 unk0;
    s32 unk4;
    s32 id;
    s32 flags;
    u64 base;
} Counter;

typedef struct TimerSys {
    u8 pad[0x1C];
    s32 cur;
} TimerSys;

extern volatile TimerSys D_006A2E20;

u64 iGetTimerSystemTime(void);
s32 InsertAlarm(Counter *);
void SetNextComp(u64);

s32 iStartTimerCounter(s32 id)
{
    Counter *c = (Counter *)(((u32)id >> 10) << 6);
    u64 now;
    s32 flags;

    if (id < 0 || (id & 0x3FF) != c->id) {
        return 0x80008002;
    }
    if (D_006A2E20.cur == id) {
        return 0x80000010;
    }
    if (c->flags & 1) {
        return 1;
    }
    now = iGetTimerSystemTime();
    c->base = now;
    flags = c->flags | 1;
    c->flags = flags;
    if (flags & 2) {
        InsertAlarm(c);
        SetNextComp(now);
    }
    return 0;
}
