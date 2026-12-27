#include "common.h"
#include "m2c_macros.h"

M2C_UNK BgmTask_fadeVolume();
s32 SHandle_h2p();
s32 SHandle_isAlive();

/* Lets the volume of a piece of background music glide to a value from 0 to 127; the last value sets the speed. */
void bgm_fadeVolume(s128 *arg0, s32 arg1, s32 arg2) {
    if (SHandle_isAlive(arg0) & 0xFF) {
        BgmTask_fadeVolume(SHandle_h2p(arg0), arg1, arg2);
    }
}
