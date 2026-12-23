#include "common.h"

typedef struct Counter {
    u32 pad0[2];
    u32 key;
    u32 flags;
    u32 pad10[4];
    u64 schedule;
    void *handler;
    void *gp;
    void *common;
    u32 pad34[3];
} Counter;

typedef struct TimerState {
    u32 pad0[7];
    s32 cur;
} TimerState;

extern volatile TimerState D_006A2E20;

s32 UnlinkAlarm(Counter *p);
s32 InsertAlarm(Counter *p);
u64 iGetTimerSystemTime(void);
void SetNextComp(u64 t);

s32 iSetTimerHandler(s32 id, u64 schedule, void *handler, void *common)
{
    register void *gp __asm__("$28");
    Counter *p = (Counter *)(((u32)id >> 10) << 6);

    if (id < 0 || (id & 0x3FF) != p->key) {
        return 0x80008002;
    }
    if (D_006A2E20.cur == id) {
        return 0x80000010;
    }
    if (p->flags & 2) {
        UnlinkAlarm(p);
    }
    p->handler = handler;
    if (handler == 0) {
        p->flags &= ~2;
    } else {
        p->schedule = schedule;
        p->flags |= 2;
        p->gp = gp;
        p->common = common;
        if (*(volatile u32 *)&p->flags & 1) {
            InsertAlarm(p);
        }
    }
    SetNextComp(iGetTimerSystemTime());
    return 0;
}
