#include "common.h"
#include "m2c_macros.h"
s32 func_00343800();
s32 func_0058DA74();
s32 func_0058DC0C();

s32 func_0058DA14(void *arg0) {
    s32 temp_s0;
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x38);
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    (*M2C_FIELD(temp_a0, void (***)(void *), 0x40))(temp_a0 + 0x40);
    func_0058DC0C(arg0);
    if (func_00343800(temp_s0) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s8 *, 0x81) = 0;
    }
    return func_0058DA74(arg0);
}
