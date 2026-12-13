#include "common.h"

extern volatile u64 timer_overflows __asm__("D_006A2E20");
int DIntr(void);
int EIntr(void) __asm__("func_0043FBF0");

static inline u64 read_timer_2(void)
{
    register volatile u32 *counter __asm__("$3") = (volatile u32 *)0x10001000;
    register u32 mode __asm__("$8");
    register u64 shift __asm__("$9");
    register u64 overflows __asm__("$10");
    u64 ticks;

    /* Read COUNT, MODE and the serviced overflow count in order. If an overflow
       is pending, the first COUNT can predate the wrap, so sample it again. */
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "lwu %0,0(%4)\n\t"
        "lw %1,16(%4)\n\t"
        "ld %2,%5\n\t"
        "andi %3,%1,0x800\n\t"
        "beq %3,$0,1f\n\t"
        "addiu %3,$0,2\n\t"
        "lwu %0,0(%4)\n\t"
        "daddiu %2,%2,1\n"
        "1:\n\t"
        ".set pop"
        : "=&r"(ticks), "=&r"(mode), "=&r"(overflows), "=&r"(shift)
        : "r"(counter), "m"(timer_overflows)
        : "memory");

    /* The four clock modes convert to bus-clock ticks with shifts of 0, 4, 8 and 16. */
    mode &= 3;
    overflows <<= 16;
    if (!mode)
        shift = 0;
    ticks |= overflows;
    shift <<= mode;
    __asm__("dsllv %0,%0,%1" : "+r"(ticks) : "r"(shift));
    return ticks;
}

u64 iGetTimerSystemTime(void)
{
    return read_timer_2();
}

u64 GetTimerSystemTime(void)
{
    int enabled = DIntr();
    register u64 ticks __asm__("$16") = read_timer_2();
    if (enabled)
        EIntr();
    return ticks;
}
