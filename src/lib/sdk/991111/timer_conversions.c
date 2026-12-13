#include "common.h"

typedef struct {
    u32 reserved[2];
    s32 key;
    u32 flags;
    u64 start, accumulated;
} TimerCounter;

u64 iGetTimerBaseTime(s32 id) __asm__("func_00441308");
u64 iGetTimerBaseTime(s32 id)
{
    TimerCounter *counter = (TimerCounter *)(((u32)id >> 10) << 6);
    if (id < 0 || (id & 0x3ff) != counter->key)
        return -1;
    if (counter->flags & 1)
        return counter->start - counter->accumulated;
    return 0;
}

#define BUS_CLOCK 147456000u

void TimerBusClock2USec(u64 clocks, u32 *seconds, u32 *microseconds) __asm__("func_004415D8");
void TimerBusClock2USec(u64 clocks, u32 *seconds, u32 *microseconds)
{
    u32 sec = (u32)(clocks / BUS_CLOCK);
    if (seconds)
        *seconds = sec;
    if (microseconds)
        *microseconds = ((clocks - (u64)sec * BUS_CLOCK) * 1000000) / BUS_CLOCK;
}

void SetT2(volatile u32 *reg, u32 value);

void SetT2_COUNT(u32 value) __asm__("func_00440480");
void SetT2_COUNT(u32 value) { SetT2((volatile u32 *)0xb0001000, value); }

void SetT2_MODE(u32 value) __asm__("func_00440490");
void SetT2_MODE(u32 value) { SetT2((volatile u32 *)0xb0001010, value); }

void SetT2_COMP(u32 value) __asm__("func_004404A0");
void SetT2_COMP(u32 value) { SetT2((volatile u32 *)0xb0001020, value); }
