#include "common.h"
#include "m2c_macros.h"

s32 PlayerBody_hasInput(void *, M2C_UNK);
s128 PlayerBody_getLeftDirection(void *);
M2C_UNK Heading_turnTo(void *, s128, f32);

void PlayerBody_turnToLeft(void *arg0, f32 fparg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x47D) == 0) && (PlayerBody_hasInput(arg0, 2) != 0)) {
        Heading_turnTo(arg0 + 0xE0, PlayerBody_getLeftDirection(arg0), fparg0);
    }
}
