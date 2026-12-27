#include "common.h"
#include "m2c_macros.h"

M2C_UNK Ribbon_construct(s32, s32);
s32 operator_new(M2C_UNK);

/* Makes an empty skid mark with room for a number of points; copy for derived classes, which nothing calls. */
void SkidMark_construct_base(s32 *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = operator_new(0x24);
    Ribbon_construct(temp_v0, arg1);
    *arg0 = temp_v0;
}
