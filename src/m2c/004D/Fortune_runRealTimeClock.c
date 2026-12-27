#include "common.h"

void FortuneDate_setDate();
void FortuneDate_setTime();
void Task_pushStep();
s32 secondsToFrames(f32);
s32 sceCdReadClock(void *);
void sceScfGetLocalTimefromRTC(void *);

static inline s32 DecodeBcd(u8 v)
{
    return ((v >> 4) * 10 + (v & 15));
}

/* Reads the clock of the console as local time into the current date, once per second as a task and once from the
 * constructor. */
void Fortune_runRealTimeClock(s32 arg0, s32 arg1) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 temp_s1;

    temp_s1 = arg0 + 0x310;
    if (sceCdReadClock(sp) != 0) {
#ifndef VERSION_SCPS_15096
        sceScfGetLocalTimefromRTC(sp);
#endif
        s32 year = DecodeBcd(sp[7]);
        s32 month = DecodeBcd(sp[6]);
        s32 day = DecodeBcd(sp[5]);
        FortuneDate_setDate(temp_s1, year + 2000, month, day);
        s32 hour = DecodeBcd(sp[3]);
        s32 minute = DecodeBcd(sp[2]);
        s32 second = DecodeBcd(sp[1]);
        FortuneDate_setTime(temp_s1, hour, minute, second);
    }
    if (arg1 != 0) {
        Task_pushStep(arg1, 0x80000001, secondsToFrames(1.0f));
    }
}
