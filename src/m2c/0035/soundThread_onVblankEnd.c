#include "common.h"

/* Sony libkernel ExitHandler(): leave an INTC handler (eestruct.h). */
#define ExitHandler() __asm__ volatile("sync.l; ei")

extern s32 D_00697D6C;
extern s32 D_00697D60;
extern s32 iCancelWakeupThread(s32 thid);
extern s32 iWakeupThread(s32 thid);

/* INTC handler: count, then wake the waiting thread. */
s32 soundThread_onVblankEnd(s32 cause)
{
    D_00697D6C++;
    iCancelWakeupThread(D_00697D60);
    iWakeupThread(D_00697D60);
    ExitHandler();
    return 0;
}
