#include "common.h"
#include "m2c_macros.h"

s32 PlayerBody_hasInput(void *, M2C_UNK);
s128 PlayerBody_getRightDirection(void *);
M2C_UNK Heading_turnTo(void *, s128, f32);

void PlayerBody_turnToRight(void *arg0, f32 fparg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x47D) == 0) && (PlayerBody_hasInput(arg0, 4) != 0)) {
        Heading_turnTo(arg0 + 0xE0, PlayerBody_getRightDirection(arg0), fparg0);
    }
}
