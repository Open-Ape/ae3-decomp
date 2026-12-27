#include "common.h"
#include "m2c_macros.h"
s32 SoundStream_play();
s32 SoundStream_setVolume();
f32 SoundConfig_getMusicVolume(s32, f32);
extern void *D_006477E8;
extern s32 D_006981A8;

/* Continues the streamed song after a pause with the chosen music volume, or silently during the genie's dance. */
void music_resumeStream(void)
{
    s32 temp_t7;
    s32 var_a1;
    void *temp_s0;

    temp_t7 = M2C_FIELD(D_006477E8, s32 *, 0x48);
    if (temp_t7 >= 0) {
        SoundStream_play(temp_t7);
        temp_s0 = D_006477E8;
        var_a1 = 0;
        if ((u32)(M2C_FIELD(temp_s0, s32 *, 4) - 6) < 2U) {
            if (M2C_FIELD(temp_s0, s32 *, 0x48) >= 0) {
                SoundStream_setVolume(M2C_FIELD(temp_s0, s32 *, 0x48), var_a1);
            }
        } else if (M2C_FIELD(temp_s0, s32 *, 0x48) >= 0) {
            var_a1 = (s32)(SoundConfig_getMusicVolume(D_006981A8, 1.0f) * 100.0f);
            SoundStream_setVolume(M2C_FIELD(temp_s0, s32 *, 0x48), var_a1);
        }
    }
}
