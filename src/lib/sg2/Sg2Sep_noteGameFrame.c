#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 D_0072C4B8;

void Sg2Sep_noteGameFrame(void) {
    s32 old = DIntr();
    D_0072C4B8 = 0;
    if (old) {
        EIntr();
    }
}
