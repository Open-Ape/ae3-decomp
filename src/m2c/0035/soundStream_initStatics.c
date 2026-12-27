#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoundStream_construct(M2C_UNK *);
extern M2C_UNK D_00742C48;

/* Makes or destroys the only global object of this file, the sound streams. */
void soundStream_initStatics(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 ^ 0xFFFF;
    if ((temp_s0 | (arg0 ^ 1)) == 0) {
        SoundStream_construct(&D_00742C48);
    }
    if ((temp_s0 | arg0) == 0) {
        SoundStream_destruct(&D_00742C48);
    }
}
