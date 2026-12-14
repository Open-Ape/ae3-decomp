#include "common.h"
#include "m2c_macros.h"
s32 func_0018C1CC(void *, void *, f32);

s32 func_001B63CC(void *arg0) {
    u8 sp[0x10];
    *(s128 *)sp = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x38), s128 *, 0x40);
    func_0018C1CC(arg0 + 0x34, sp, 1.0f);
    return 0;
}
