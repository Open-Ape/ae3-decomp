#include "common.h"
#include "m2c_macros.h"
/* matching device: this folder has no VU0 registers to allocate; the draws of the Japanese version name theirs. */
#define RANDOM_RANGE_REGISTER "vf1"
#include "random_range.h"

void func_0059DB1C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1D0) != 0) {
        /* matching device: this limit is set before the first number is drawn. */
        f32 low = -5.0f;
        M2C_FIELD(arg0, f32 *, 0x5C) = randomRange(-1.2217302f, 1.2217302f);
        M2C_FIELD(arg0, f32 *, 0x64) = randomRangeIn("vf2", low, 15.0f);
    } else {
        /* matching device: as above. */
        f32 high = 20.0f;
        M2C_FIELD(arg0, f32 *, 0x5C) = randomRange(-0.3490658f, 0.3490658f);
        M2C_FIELD(arg0, f32 *, 0x64) = randomRangeIn("vf2", -13.0f, high);
    }
    M2C_FIELD(arg0, f32 *, 0x54) = randomRange(-3.1415923f, 3.1415923f);
}
