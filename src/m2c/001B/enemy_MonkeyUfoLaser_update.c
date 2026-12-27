#include "common.h"
#include "m2c_macros.h"

/* Advances the active laser's frame counter and wraps it to zero at eight. */
void enemy_MonkeyUfoLaser_update(void *arg0) {
    s32 temp_t7;

    if (M2C_FIELD(arg0, u8 *, 0x28) != 0) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 0x2C) + 1;
        M2C_FIELD(arg0, s32 *, 0x2C) = temp_t7;
        if (temp_t7 >= 8) {
            M2C_FIELD(arg0, s32 *, 0x2C) = 0;
        }
    }
}
