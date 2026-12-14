/* matching device: asm body (mfc0/mtc0, sync.p, nop) */
#include "common.h"

enum { STATUS_INTERRUPT_ENABLE = 0x10000 };

void SetT2(volatile u32 *address, u32 value)
{
    u32 initial, status;

    __asm__ volatile("mfc0 %0,$12" : "=r"(initial));
    initial &= STATUS_INTERRUPT_ENABLE;
    if (initial) {
        do {
            __asm__ volatile(
                ".set push\n\t"
                ".set noreorder\n\t"
                "di\n\t"
                "sync.p\n\t"
                "mfc0 %0,$12\n\t"
                ".set pop"
                : "=r"(status) : : "memory");
            status &= STATUS_INTERRUPT_ENABLE;
            __asm__ volatile("nop");
        } while (status);
    }

    /* Enter error level for the timer write and restore the caller via ErrorEPC. */
    __asm__ volatile("mfc0 %0,$12\n\tsync.p" : "=r"(status));
    status = (status | 6) ^ 2;
    status |= initial;
    __asm__ volatile("mtc0 %0,$12\n\tsync.p" : : "r"(status) : "memory");
    *address = value;
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "mtc0 $31,$30\n\t"
        "sync.p\n\t"
        "eret\n\t"
        ".set pop"
        : : : "memory");
}
