#include "common.h"
#include "m2c_macros.h"

f32 I3dCurve_getNumber(void *, f32);

/* Returns a number of a model file at a time, from its curve or its fixed value; used for the blend weights of a shape. */
f32 I3dAnimatedNumber_getValueAt(void *arg0, f32 argf0) {
    s32 temp_t6;

    temp_t6 = *M2C_FIELD(arg0, s32 **, 8);
    if (temp_t6 != 0) {
        return I3dCurve_getNumber(temp_t6, argf0);
    }
    return *M2C_FIELD(arg0, f32 **, 0);
}
