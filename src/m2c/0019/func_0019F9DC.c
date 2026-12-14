#include "common.h"
#include "m2c_macros.h"
s32 func_0018C1CC(void *, void *, f32);

s32 func_0019F9DC(void *arg0) {
    u8 sp[0x10];
    *(s128 *)sp = M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), s128 *, 0x40);
    func_0018C1CC(arg0 + 0x2FDC, sp, 1.0f);
    return 0;
}
