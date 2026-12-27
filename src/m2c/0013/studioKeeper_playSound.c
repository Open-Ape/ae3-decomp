#include "common.h"
#include "m2c_macros.h"

M2C_UNK studioKeeper_getSoundName();
M2C_UNK sound_play();
s32 strlen_call() __asm__("strlen"); /* Plays the sound effect with this number at once, as a sample in the sound screen. */
/* a call of strlen; under its own name the compiler would only look at the first letter */

void studioKeeper_playSound(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    u8 sp20[0x20];

    studioKeeper_getSoundName(sp, arg0, arg1);
    if (strlen_call(sp) != 0) {
        studioKeeper_getSoundName(sp20, arg0, arg1);
        sound_play(sp20);
    }
}
