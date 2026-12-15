#include "common.h"
#include "m2c_macros.h"
f32 func_0034522C(void *);
f32 func_00344DC4(void *);
void *func_00335FD4(void *, s32, u8, s32);

void *func_0059C374(void *arg0)
{
    void *s0 = M2C_FIELD(arg0, void **, 0x20);
    if (func_0034522C(s0) > 0.9f) {
        u8 far = 8.0f <= func_00344DC4(s0);
        return func_00335FD4(s0, far ? 2 : 1, far, 0);
    }
    return 0;
}
