#include "common.h"
#include "m2c_macros.h"
s32 sound_playAt(s32 *, s128, s32, s32, s32, s32, s32, f32);
s32 SHandle_isAlive();
s32 SHandle_none(void);

/* Plays a sound at the supplied position, replaces the stored handle and reports whether the new sound is live. */
s32 enemySound_playAt(s32 *arg0, M2C_UNK *arg1, s128 *arg2, f32 fparg0) {
    s32 temp_v0;

    if ((u8)SHandle_isAlive(*arg0)) {
        *arg0 = SHandle_none();
    }
    temp_v0 = sound_playAt(arg1, *arg2, 0x40, 0x40, 1, 0, 0, fparg0);
    *arg0 = temp_v0;
    SHandle_isAlive(temp_v0);
    return SHandle_isAlive(*arg0) & 0xFF;
}
