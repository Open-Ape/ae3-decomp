#include "common.h"
#include "m2c_macros.h"

void PlayerEffects_reset(void *);

void PlayerBody_resetEffects(s32 arg0) {
    PlayerEffects_reset((void *)(arg0 + 0x3D0));
}
