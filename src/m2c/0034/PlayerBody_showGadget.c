#include "common.h"
#include "m2c_macros.h"

M2C_UNK Costume_showWeapon(s32, M2C_UNK);

void PlayerBody_showGadget(void *arg0) {
    s32 temp_t7;

    M2C_FIELD(arg0, s8 *, 0x43C) = 1;
    temp_t7 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7 != 0) {
        Costume_showWeapon(temp_t7, 1);
    }
}
