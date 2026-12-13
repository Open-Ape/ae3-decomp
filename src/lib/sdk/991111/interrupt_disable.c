#include "common.h"

enum { STATUS_INTERRUPT_ENABLE = 0x10000 };

int DIntr(void)
{
    register u32 initial __asm__("$3");
    register int enabled __asm__("$4");
    u32 status;

    __asm__ volatile("mfc0 %0,$12" : "=r"(initial));
    initial &= STATUS_INTERRUPT_ENABLE;
    enabled = initial != 0;
    if (initial) {
        /* Retry until the status register reflects the disable instruction. */
        do {
            register u32 mask __asm__("$3");
            __asm__ volatile("di\n\tsync.p\n\tmfc0 %0,$12" : "=r"(status) : : "memory");
            mask = STATUS_INTERRUPT_ENABLE;
            __asm__("" : "+r"(mask));
            status &= mask;
            __asm__ volatile("nop\n\tnop");
        } while (status);
        return enabled;
    }

    __asm__("" : "+r"(initial));
    enabled = 0;
    __asm__("" : "+r"(enabled));
    return enabled;
}
