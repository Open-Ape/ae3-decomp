#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 SetT2_MODE(u32);
u64 iGetTimerSystemTime(void);
void SetNextComp(u64);

s32 StartTimerSystemTime(void)
{
    s32 intr = DIntr();
    u32 mode = *(volatile u32 *)0x10001010;

    if (mode & 0x80) {
        if (intr) {
            EIntr();
        }
        return 1;
    }
    SetT2_MODE((mode & ~0xC00) | 0x80);
    SetNextComp(iGetTimerSystemTime());
    if (intr) {
        EIntr();
    }
    return 0;
}
