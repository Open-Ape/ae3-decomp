#include "common.h"
#include "m2c_macros.h"

/* Adds to or takes from the player's health, 0 to 10; with an odd number of points a hit costs only one. */
void MGSPlayerBody_addHealth(void *arg0, s32 arg1) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 var_a1;

    var_a1 = arg1;
    if (var_a1 < 0) {
        var_a1 = (M2C_FIELD(arg0, s32 *, 0x70C) & 1) ? -1 : var_a1;
    }
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x70C) + var_a1;
    temp_t7_2 = (temp_t7 < 0) ? 0 : temp_t7;
    M2C_FIELD(arg0, s32 *, 0x70C) = temp_t7_2;
    if (temp_t7_2 >= 0xB) {
        M2C_FIELD(arg0, s32 *, 0x70C) = 0xA;
    }
}
