#include "common.h"

typedef struct {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    u32 option;
} SemaParam;

extern s32 D_0072B348;
extern s32 CreateSema(SemaParam *p);
extern s32 DeleteSema(s32 sema);
extern s32 WaitSema(s32 sema);
extern u64 TimerUSec2BusClock(u32 sec, u32 usec);
extern s32 SetTimerAlarm(u64 clock, void *handler, void *common);
extern void _DelayThreadHandler(void);

s32 DelayThread(s32 usec)
{
    SemaParam p;
    s32 sema;
    s32 alarm;
    u32 status;

    __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    if (!(status & 0x10000)) {
        return 0x80008008;
    }
    p.maxCount = 1;
    p.option = (u32)&D_0072B348;
    p.initCount = 0;
    sema = CreateSema(&p);
    if (sema < 0) {
        return 0x80008003;
    }
    alarm = SetTimerAlarm(TimerUSec2BusClock(0, usec), _DelayThreadHandler, (void *)sema);
    if (alarm < 0) {
        DeleteSema(sema);
        return alarm;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return 0;
}
