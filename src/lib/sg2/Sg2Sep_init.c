#include "common.h"

s32 Sg2Callbacks_setAt(s32, void *);
s32 Sg2Sep_update();
s32 D_0072C4B8;
s32 D_0072C634;

s32 Sg2Sep_init(void) {
    D_0072C4B8 = 0;
    D_0072C634 = 1;
    Sg2Callbacks_setAt(1, Sg2Sep_update);
    return 0;
}
