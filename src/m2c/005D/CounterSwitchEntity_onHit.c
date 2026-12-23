#include "common.h"
#include "m2c_macros.h"

f32 Timer_get(f32 *);

s32 CounterSwitchEntity_onHit(void *self) {
    f32 *timer = (f32 *)((u8 *)self + 0x230);
    s32 result;
    if (Timer_get(timer) > 0.5f) {
        M2C_FIELD(self, s32 *, 0x234) = M2C_FIELD(self, s32 *, 0x230) = 0;
        result = M2C_FIELD(self, s8 *, 0x79) = 1;
    } else {
        result = 0;
    }
    return result;
}
