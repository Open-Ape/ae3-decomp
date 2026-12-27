#include "common.h"

s32 Sg2Slot_isGoodIndex(u32 arg0);
s32 DIntr(void);
s32 EIntr(void);
s32 D_0072C668[2];
s32 D_0072C658[2];



void Sg2Slot_removeFromCommandTenMask(u32 arg0, s32 arg1) {
    if (Sg2Slot_isGoodIndex(arg0)) {
        s32 old = DIntr();
        D_0072C658[arg0] &= ~arg1;
        if (old) {
            EIntr();
        }
    }
}
