#include "common.h"
#include "m2c_macros.h"

void *(***EffectHandle_playback(M2C_UNK *))(M2C_UNK);
extern void *(**gameRandom)(M2C_UNK *);

void PlayerBody_reportHit(void *arg0, s32 arg1, s128 arg2, s128 arg3) {
    M2C_FIELD(arg0, s128 *, 0x8E0) = arg2;
    M2C_FIELD(arg0, s128 *, 0x8F0) = arg3;
    arg1 |= M2C_FIELD(arg0, u8 *, 0x475);
    M2C_FIELD(arg0, u8 *, 0x475) = arg1;
}
