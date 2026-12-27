#include "common.h"
#include "m2c_macros.h"

s32 sound_playAt(void *, s128, s32, s32, u8, s32, u8, f32);

/* Plays the sounds of the sequence whose time lies in the last frame, at the place of the monkey. */
void PathSequencePlayer_playSounds(void *arg0, f32 fparg0, f32 fparg1) {
    f32 temp_f0;
    s32 temp_t5;
    void *temp_t6;
    void *temp_t7;

loop_1:
    temp_t6 = M2C_FIELD(arg0, void **, 4);
    temp_t5 = M2C_FIELD(arg0, s32 *, 0x18);
    if (temp_t5 < M2C_FIELD(temp_t6, s32 *, 0x14)) {
        temp_t7 = M2C_FIELD(temp_t6, u8 **, 0x10) + (temp_t5 * 0x30);
        temp_f0 = M2C_FIELD(temp_t7, f32 *, 0x20);
        if ((fparg0 <= temp_f0) && (temp_f0 < fparg1)) {
            sound_playAt(temp_t7, M2C_FIELD(M2C_FIELD(arg0, void **, 8), s128 *, 0x40), 0x40, 0x40, 0, 0, 0, 1.0f);
            M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x18) + 1);
            goto loop_1;
        }
    }
}
