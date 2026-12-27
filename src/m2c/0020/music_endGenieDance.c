#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoundStream_setVolume(s32, s32);
void bgm_resume(s32);
f32 SoundConfig_getMusicVolume(s32, f32);
M2C_UNK genieSongs_stopSelected(void);
extern u8 preference_disable_bgm;
extern void *D_006477E8;
extern s32 D_006981A8;

/* Ends the song that the genie dances to and lets the song below it, of the costume or the boss, go on. */
void music_endGenieDance(void) {
    s32 var_t6;
    void *var_s0;

    if (preference_disable_bgm == 0) {
        var_s0 = D_006477E8;
        if (M2C_FIELD(var_s0, s32 *, 4) == 6) {
            var_t6 = M2C_FIELD(var_s0, s32 *, 0);
            if (var_t6 != 1) {
                bgm_resume(M2C_FIELD(var_s0, s32 *, 0x40));
                genieSongs_stopSelected();
                M2C_FIELD(var_s0, s32 *, 0x40) = 0;
                var_s0 = D_006477E8;
                var_t6 = M2C_FIELD(var_s0, s32 *, 0);
            }
            if (var_t6 == 0) {
                bgm_resume(M2C_FIELD(var_s0, s32 *, 0x38));
            } else if (var_t6 == 2) {
                if (M2C_FIELD(var_s0, s32 *, 0x48) >= 0) {
                    SoundStream_setVolume(M2C_FIELD(var_s0, s32 *, 0x48), (s32) (SoundConfig_getMusicVolume(D_006981A8, 1.0f) * 100.0f));
                }
            }
            M2C_FIELD(D_006477E8, s32 *, 4) = 5;
        }
    }
}
