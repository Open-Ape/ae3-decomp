#include "common.h"
#include "m2c_macros.h"
#include "random_range.h"

void func_0059DB1C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1D0) != 0) {
        /* matching device: this limit is set before the first number is drawn. */
        f32 low = -5.0f;
        M2C_FIELD(arg0, f32 *, 0x5C) = randomRange(-1.2217302f, 1.2217302f);
        M2C_FIELD(arg0, f32 *, 0x64) = randomRange(low, 15.0f);
    } else {
        /* matching device: as above. */
        f32 high = 20.0f;
        M2C_FIELD(arg0, f32 *, 0x5C) = randomRange(-0.3490658f, 0.3490658f);
        M2C_FIELD(arg0, f32 *, 0x64) = randomRange(-13.0f, high);
    }
    M2C_FIELD(arg0, f32 *, 0x54) = randomRange(-3.1415923f, 3.1415923f);
}
