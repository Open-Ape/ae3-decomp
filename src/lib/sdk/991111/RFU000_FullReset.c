#include "common.h"

/* matching device: EE syscall service register and result */
int RFU000_FullReset(void)
{
    register int service __asm__("$3");
    register int result __asm__("$2");
    /* matching device: service zero uses addiu instead of move */
    __asm__("addiu %0,$0,0" : "=r"(service));
    __asm__ volatile ("syscall" : "=r"(result), "+r"(service) : : "memory");
    return result;
}
