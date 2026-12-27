#include "common.h"
#include "m2c_macros.h"

s32 DIntr();
void Sg2Sep_stopAllOfBank();
s32 Sg2Sequence_closeAllOfBank();
s32 vab_isOpen();
s32 vab_clearSlot();
s32 EIntr();

s32 vab_close(s32 arg0) {
    s32 value;
    s32 state = DIntr();
    if (!vab_isOpen(arg0)) {
        if (state)
            EIntr();
        return -1;
    }
    Sg2Sequence_closeAllOfBank(arg0);
    Sg2Sep_stopAllOfBank(arg0);
    value = vab_clearSlot(arg0);
    if (state)
        EIntr();
    return value;
}
