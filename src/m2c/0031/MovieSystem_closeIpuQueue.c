#include "common.h"
#include "m2c_macros.h"

M2C_UNK ipuQueue_close();
s32 (***playerCamera_findInterface())(M2C_UNK);
extern s32 D_00696FC8;

/* Signs a user of the picture decoder off and closes its queue behind the last one. */
void MovieSystem_closeIpuQueue(void) {
    s32 temp_t7;

    temp_t7 = D_00696FC8 - 1;
    D_00696FC8 = temp_t7;
    if (temp_t7 == 0) {
        ipuQueue_close();
    }
}
