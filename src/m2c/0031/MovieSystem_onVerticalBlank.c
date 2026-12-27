#include "common.h"

/* Sony libkernel ExitHandler(): leave an INTC handler (eestruct.h). */
#define ExitHandler() __asm__ volatile("sync.l; ei")

extern u64 D_00696FD0;

/* MovieSystem INTC 3 (VBLANK start) handler: count frames. */
s32 MovieSystem_onVerticalBlank(s32 cause)
{
    D_00696FD0++;
    ExitHandler();
    return 0;
}
