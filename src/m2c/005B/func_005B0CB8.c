#include "common.h"
#include "m2c_macros.h"
/* matching device: this folder has no VU0 registers to allocate; the draws of the Japanese version name theirs. */
#define RANDOM_RANGE_REGISTER "vf1"
#include "random_range.h"

s32 func_00350988();                                /* extern */
extern M2C_UNK D_00713040;

void func_005B0CB8(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) ((func_0036F508(&D_00698E48, 0, 2) * 2) - 1);
    M2C_FIELD(arg0, f32 *, 0x60) = randomRange(50.0f, 80.0f);
    M2C_FIELD(arg0, f32 *, 0x64) = randomRange(1.0f, 20.0f);
    M2C_FIELD(arg0, f32 *, 0x5C) = randomRange(-0.5235987f, 0.5235987f);
    M2C_FIELD(arg0, f32 *, 0x54) = randomRange(-1.0471973f, 1.0471973f);
    if (func_00350988() == 4) {
        M2C_FIELD(arg0, M2C_UNK **, 0xC0) = &D_00713040;
    }
}
