#include "common.h"
#include "m2c_macros.h"

void bgm_pause(s32);
s32 SoundStream_setVolume(u32, s32);
s32 genieSongs_playSelected(void);
void bgm_setVolume(void *, f32);
extern u8 preference_disable_bgm;
extern void *D_006477E8;

/* Starts the song that the genie dances to and silences the song of the costume or the boss meanwhile; has no effect
 * on music in boss areas except boss4_a. */
void music_startGenieDance(void) {
    s32 temp_a0;
    s32 temp_t6;
    s32 temp_v0;
    void *temp_s0;

    if (preference_disable_bgm == 0) {
        if (M2C_FIELD(D_006477E8, s32 *, 4) == 5) {
            temp_t6 = M2C_FIELD(D_006477E8, s32 *, 0);
            if (temp_t6 == 0) {
                bgm_pause(M2C_FIELD(D_006477E8, s32 *, 0x38));
            } else if (temp_t6 == 2) {
                temp_a0 = M2C_FIELD(D_006477E8, s32 *, 0x48);
                if (temp_a0 >= 0) {
                    SoundStream_setVolume(temp_a0, 0);
                }
            }
            temp_s0 = D_006477E8;
            if (M2C_FIELD(temp_s0, s32 *, 0) != 1) {
                temp_v0 = genieSongs_playSelected();
                M2C_FIELD(temp_s0, s32 *, 0x40) = temp_v0;
                bgm_setVolume((void *)temp_v0, 1.0f);
            }
            M2C_FIELD(D_006477E8, s32 *, 4) = 6;
        }
    }
}
