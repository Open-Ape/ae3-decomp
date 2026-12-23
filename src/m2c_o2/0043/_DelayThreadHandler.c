#include "common.h"

/* Sony eekernel.h: an interrupt handler ends with ExitHandler(), which the SDK defines as this macro. */
#define ExitHandler() __asm__ __volatile__("sync.l; ei")

s32 iSignalSema(s32 arg);

/* Interrupt handler: passes its fourth argument on to iSignalSema, then re-enables interrupts */
s32 _DelayThreadHandler(s32 cause, void *arg, void *addr, s32 a3) {
    iSignalSema(a3);
    ExitHandler();
    return 0;
}
