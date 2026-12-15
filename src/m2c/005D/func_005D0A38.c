#include "common.h"
#include "m2c_macros.h"

f32 func_0037A6E4(f32 *);

s32 func_005D0A38(void *self) {
    f32 *timer = (f32 *)((u8 *)self + 0x230);
    s32 result;
    if (func_0037A6E4(timer) > 0.5f) {
        M2C_FIELD(self, s32 *, 0x234) = M2C_FIELD(self, s32 *, 0x230) = 0;
        result = M2C_FIELD(self, s8 *, 0x79) = 1;
    } else {
        result = 0;
    }
    return result;
}
