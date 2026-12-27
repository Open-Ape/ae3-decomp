#include "common.h"
#include "m2c_macros.h"

void bgm_pause();
void bgm_resume();
extern u8 preference_disable_bgm;
extern M2C_UNK *D_006477E8;

/* Pauses the song of the costume again and continues the song of the genie's dance after an interruption. */
void music_resumeGenieDance(void) {
    void *state;
    if (preference_disable_bgm != 0) return;
    state = D_006477E8;
    if (M2C_FIELD(state, s32 *, 4) == 7) {
        if (M2C_FIELD(state, s32 *, 0) == 0) {
            bgm_pause(M2C_FIELD(state, s32 *, 0x38));
        }
        state = D_006477E8;
        if (M2C_FIELD(state, s32 *, 0) != 1) {
            bgm_resume(M2C_FIELD(state, s32 *, 0x40));
        }
        M2C_FIELD(D_006477E8, s32 *, 4) = 6;
    }
}
