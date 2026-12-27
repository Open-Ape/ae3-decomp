#include "common.h"
#include "m2c_macros.h"

f32 bgm_getPlayedTime();
extern u8 preference_disable_bgm;
extern s32 *D_006477E8;

/* Seconds since the beginning of the song of the genie's dance; in boss areas and without music the counted time. */
f32 music_getGenieDanceTime(void) {
    s32 *temp_s0;

    temp_s0 = D_006477E8;
    if (M2C_FIELD(temp_s0, s32 *, 0) != 1) {
        if (preference_disable_bgm == 0) {
            M2C_FIELD(temp_s0, f32 *, 0x44) = bgm_getPlayedTime(M2C_FIELD(temp_s0, s32 *, 0x40));
        }
    }
    return M2C_FIELD(D_006477E8, f32 *, 0x44);
}
