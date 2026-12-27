#include "common.h"
#include "m2c_macros.h"

void BgmTask_stop(s32, s32);
s32 SHandle_h2p(s32);
s32 SHandle_isAlive(s32);

/* Stops a piece of background music at the next update of its task; with 1 it is silenced at once. */
void bgm_stop(s32 arg0, u8 arg1) {
    if ((SHandle_isAlive(arg0) & 0xFF) != 0) {
        BgmTask_stop(SHandle_h2p(arg0), arg1);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}
