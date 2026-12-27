#include "common.h"
#include "m2c_macros.h"

void CTask_kill(s32);
s32 SHandle_h2p(s32);
s32 SHandle_isAlive(s32);

/* Ends the task of a piece of background music; called as last step after stopping and unloading it. */
void bgm_kill(s32 arg0) {
    if ((SHandle_isAlive(arg0) & 0xFF) != 0) {
        CTask_kill(SHandle_h2p(arg0));
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}
