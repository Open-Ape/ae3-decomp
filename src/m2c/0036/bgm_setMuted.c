#include "common.h"
#include "m2c_macros.h"

void BgmTask_setMuted(s32, s32);
s32 SHandle_h2p(s32);
s32 SHandle_isAlive(s32);

/* Keeps a piece of background music silent, or lets it be heard again; used while the sound cache is still being
 * exchanged. */
void bgm_setMuted(s32 arg0, u8 arg1) {
    if ((SHandle_isAlive(arg0) & 0xFF) != 0) {
        BgmTask_setMuted(SHandle_h2p(arg0), arg1);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}
