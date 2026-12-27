#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
void SoundEffect_setVolume(s32, s32);
s32 sound_play(M2C_UNK *);
s32 SHandle_h2p(s32);
extern u8 D_0069820C;
extern s32 D_00698210;
extern u8 D_00698214;
extern M2C_UNK D_007153F0;

/* Test that plays the cursor sound at a lower volume each time a debug number changes, beginning with 127; nothing
 * changes that number. */
void SoundTester_testCursorSoundVolume(void) {
    u8 sp[0x20];
    if (D_0069820C != D_00698214) {
        Octaword_fromText(sp, &D_007153F0);
        SoundEffect_setVolume(SHandle_h2p(sound_play(sp)), D_00698210);
        D_00698214 = D_0069820C;
        D_00698210 = (D_00698210 - 0x10) & 0x7F;
    }
}
