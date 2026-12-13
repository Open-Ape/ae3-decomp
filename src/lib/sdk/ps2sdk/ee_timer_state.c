/*
# _____     ___ ____     ___ ____
#  ____|   |    ____|   |        | |____|
# |     ___|   |____ ___|    ____| |    \    PS2DEV Open Source Project.
#-----------------------------------------------------------------------
# Copyright ps2dev - http://www.ps2dev.org
# Licenced under Academic Free License version 2.0
# Review ps2sdk README & LICENSE files for further details.
*/
#include "common.h"

typedef struct counter_struct_ counter_struct_t;
typedef struct timer_ee_global_struct_
{
    volatile u64 timer_handled_count;
    s32 intc_handler;
    volatile u32 timer_counter_total;
    volatile u32 timer_counter_used;
    counter_struct_t *timer_counter_buf_free;
    counter_struct_t *timer_counter_buf_alarm;
    volatile s32 current_handling_timer_id;
} timer_ee_global_struct;

extern timer_ee_global_struct g_Timer;
enum { INTC_TIM2 = 11, COUNTER_COUNT = 128 };
#define T2_MODE ((volatile u32 *)0x10001010)
int DIntr(void);
int EIntr(void);
int RemoveIntcHandler(int cause, int id);
int DisableIntc(int cause);
void SetT2_MODE(u32 value);
void SetT2_COUNT(u32 value);

__attribute__((weak)) s32 EndTimer(void)
{
    u32 oldintr;

    if (g_Timer.intc_handler < 0)
    {
        return 0x80008001; // EINIT
    }
    if (g_Timer.timer_counter_used != 0)
    {
        return 0x80000010; // EBUSY
    }
    oldintr = DIntr();
    if (RemoveIntcHandler(INTC_TIM2, g_Timer.intc_handler) == 0)
    {
        DisableIntc(INTC_TIM2);
        SetT2_MODE((1 << 11) | (1 << 10));
        SetT2_COUNT(0);
    }
    g_Timer.timer_handled_count = 0;
    g_Timer.intc_handler = -1;
    if (oldintr != 0)
    {
        EIntr();
    }
    return 0;
}

s32 GetTimerPreScaleFactor(void)
{
    if (g_Timer.intc_handler < 0)
    {
        return 0x80008001; // EINIT
    }
    return (*T2_MODE) & 3;
}

s32 iGetTimerUsedUnusedCounters(u32 *used_counters, u32 *unused_counters)
{
    if (g_Timer.intc_handler < 0)
    {
        return 0x80008001; // EINIT
    }
    if (used_counters != NULL)
    {
        *used_counters = g_Timer.timer_counter_used;
    }
    if (unused_counters != NULL)
    {
        *unused_counters = COUNTER_COUNT - g_Timer.timer_counter_used;
    }
    return 0;
}
