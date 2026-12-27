#include "common.h"
#include "m2c_macros.h"

M2C_UNK playerEffects_setLoop();
M2C_UNK Octaword_fromText();
s32 sound_play();

/* Starts a sound without a place that goes on until it is stopped or replaced, such as the one of a charging attack. */
void PlayerEffects_startLoop(s32 arg0, const char *arg1, s32 arg2) {
    u8 sp[0x20];
    s32 sp20;

    Octaword_fromText(sp, arg1);
    sp20 = sound_play(sp);
    playerEffects_setLoop(&sp20, arg2);
}
