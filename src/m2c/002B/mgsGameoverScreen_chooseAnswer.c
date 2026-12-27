#include "common.h"
#include "m2c_macros.h"

void MGSGameoverScene_requestContinue(void);
void MGSGameoverScene_requestTitle(void);
void Octaword_fromText(void *, void *);
s32 sound_play(void *);
void *MenuKeys_get(void *, s32);
M2C_UNK Layout_setPictureFlags(s32, s32, M2C_UNK);
void Layout_setPictureFrame(s32, s32, f32);
extern M2C_UNK menuKeys;
extern M2C_UNK D_006F96F8;
extern M2C_UNK D_006F9708;

/* Lets the player choose between continue and exit once all lines have appeared, and passes the choice to the game
 * over scene. */
void mgsGameoverScreen_chooseAnswer(void *arg0, s32 arg1, void *arg2) {
    u8 sp[32];
    s32 temp_t7;
    void *temp_s0;

    if (M2C_FIELD(arg0, s32 *, 0x64) == 0) {
        temp_s0 = arg2 + (M2C_FIELD(arg0, s32 *, 0x68) << 5);
        Layout_setPictureFrame(arg1, M2C_FIELD(temp_s0, s32 *, 0x10), (f32) M2C_FIELD(temp_s0, s32 *, 0x18));
        temp_t7 = M2C_FIELD(temp_s0, s32 *, 0x18) + 1;
        M2C_FIELD(temp_s0, s32 *, 0x18) = temp_t7;
        if (temp_t7 >= M2C_FIELD(temp_s0, s32 *, 0x14)) {
            M2C_FIELD(temp_s0, s32 *, 0x18) = 0;
        }
        Layout_setPictureFlags(arg1, M2C_FIELD((void *)((M2C_FIELD(arg0, u32 *, 0x68) << 5) + (u32)arg2), s32 *, 0x10), 8);
        Layout_setPictureFlags(arg1, M2C_FIELD(arg2, s32 *, 0), 8);
        Layout_setPictureFlags(arg1, M2C_FIELD(arg2, s32 *, 0x20), 8);
        if (MenuKeys_get(&menuKeys, 0) == (void *)3) {
            M2C_FIELD(arg0, s32 *, 0x68) = 0;
            Octaword_fromText(sp, &D_006F96F8);
            sound_play(sp);
        }
        if (MenuKeys_get(&menuKeys, 0) == (void *)4) {
            M2C_FIELD(arg0, s32 *, 0x68) = 1;
            Octaword_fromText(sp, &D_006F96F8);
            sound_play(sp);
        }
        if ((MenuKeys_get(&menuKeys, 0) == (void *)5) || (MenuKeys_get(&menuKeys, 0) == (void *)9)) {
            if (M2C_FIELD(arg0, s32 *, 0x68) == 0) {
                MGSGameoverScene_requestContinue();
            } else {
                MGSGameoverScene_requestTitle();
            }
            Octaword_fromText(sp, &D_006F9708);
            sound_play(sp);
        }
    }
}
