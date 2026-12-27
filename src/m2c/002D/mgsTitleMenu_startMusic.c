#include "common.h"
#include "m2c_macros.h"

s32 SoundStream_open(M2C_UNK *);
M2C_UNK SoundStream_play(s32);
M2C_UNK SoundStream_setVolume(s32, s32);
f32 SoundConfig_scaleMgsMusicStream(s32, f32);
extern void *D_00693D20;
extern s32 D_006981A8;
extern M2C_UNK D_006FD838;

/* Starts the music of the title menu again when the player comes back from a radio call or the save screen. */
void mgsTitleMenu_startMusic(void) {
    s32 temp_s1;
    s32 temp_v0;
    void *temp_s0;

    temp_s0 = D_00693D20;
    if (temp_s0 != NULL) {
        temp_s1 = M2C_FIELD(temp_s0, s32 *, 0x1DC);
        if (temp_s1 == -1) {
            temp_v0 = SoundStream_open(&D_006FD838);
            M2C_FIELD(temp_s0, s32 *, 0x1DC) = temp_v0;
            if (temp_v0 != temp_s1) {
                SoundStream_play(temp_v0);
                SoundStream_setVolume(M2C_FIELD(temp_s0, s32 *, 0x1DC), (s32) (SoundConfig_scaleMgsMusicStream(D_006981A8, 1.0f) * 100.0f));
            }
        }
    }
}
