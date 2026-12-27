#include "common.h"
#include "m2c_macros.h"

M2C_UNK sdpr2_setPitch();
M2C_UNK Sg2SepSetParam();
s32 sh_isValid();

/* Sets the pitch of the sound; 4096 is the normal pitch, twice as much sounds an octave higher. */
void SoundEffect_setPitch(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u8 *, 0xC) == 0) {
        if (sh_isValid(M2C_FIELD(arg0, s32 *, 0x68)) != 0) {
            Sg2SepSetParam(M2C_FIELD(arg0, s32 *, 0x68), 0x40, arg1, 0);
        }
    } else if (M2C_FIELD(arg0, u8 *, 0x80) == 0) {
        sdpr2_setPitch(M2C_FIELD(arg0, s32 *, 0x6C), arg1);
    }
}
