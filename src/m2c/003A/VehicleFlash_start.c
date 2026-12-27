#include "common.h"
#include "m2c_macros.h"

/* Starts a color flash with its strength and the seconds of one pulse; a hit takes the place of the red pulse, but not
 * the other way round. */
void VehicleFlash_start(void *arg0, s32 arg1, f32 fparg0, f32 fparg1) {
    s32 temp_t7;

    if (M2C_FIELD(arg0, s32 *, 4) == 0) {
        goto block_4;
    }
    temp_t7 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_t7 == 0) {
        goto block_3;
    }
    if (temp_t7 >= arg1) {
        goto block_5;
    }
block_3:
block_4:
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, f32 *, 0x14) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x18) = fparg1;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 1;
    return;
block_5:
    if (temp_t7 != arg1) {
        goto block_7;
    }
    M2C_FIELD(arg0, f32 *, 0x14) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x18) = fparg1;
    M2C_FIELD(arg0, s32 *, 4) = 1;
block_7:
    return;
}
