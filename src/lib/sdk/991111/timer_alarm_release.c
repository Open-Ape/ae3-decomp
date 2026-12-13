#include "common.h"

typedef struct TimerAlarm {
    struct TimerAlarm *next;
    volatile s32 id;
    void *handler;
    void *common;
} TimerAlarm;

extern TimerAlarm *D_00771280;

int DIntr(void);
int enableInterrupts(void) __asm__("func_0043FBF0");
int iFreeTimerCounter(s32);
int freeTimerCounter(s32) __asm__("func_00440F20");

static inline void FreeAlarm(TimerAlarm *a)
{
    a->next = D_00771280;
    D_00771280 = a;
    a->id = 0;
}


s32 iReleaseTimerAlarm(s32 id)
{
    TimerAlarm *alarm = (TimerAlarm *)(((u32)id >> 8) << 4);
    s32 result;
    if (id < 0 || ((id ^ alarm->id) & 0xff))
        return 0x80008002u;
    result = iFreeTimerCounter(alarm->id);
    if (!result)
        FreeAlarm(alarm);
    return result;
}

s32 ReleaseTimerAlarm(s32 id)
{
    TimerAlarm *alarm = (TimerAlarm *)(((u32)id >> 8) << 4);
    int intr = DIntr();
    if (id < 0 || ((id ^ alarm->id) & 0xff)) {
        if (intr)
            enableInterrupts();
        return 0x80008002u;
    }
    freeTimerCounter(alarm->id);
    FreeAlarm(alarm);
    if (intr)
        enableInterrupts();
    return 0;
}
