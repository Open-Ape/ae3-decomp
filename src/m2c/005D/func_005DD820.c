#include "common.h"
#include "m2c_macros.h"

void func_00378728();
f32 func_0037A6E4();
void func_0037A738(void *, f32);
void func_005DEA94(void *);

void func_005DD820(void *arg0) {
    void *temp_s0;

    temp_s0 = arg0 + 0x240;
    M2C_FIELD(arg0, s32 *, 0x134) = (s32) (M2C_FIELD(arg0, s32 *, 0x134) + 1);
    M2C_FIELD(arg0, s32 *, 0x310) = (s32) (M2C_FIELD(arg0, s32 *, 0x310) + 1);
    func_005DEA94(arg0);
    func_00378728(M2C_FIELD(arg0, s32 *, 0x158));
    func_0037A738(temp_s0, 1.0f);
    if (0.05f < func_0037A6E4(temp_s0)) {
        (*M2C_FIELD(arg0, void (***)(void *, s32), 0x1A0))(arg0 + 0x1A0, 0);
    } else {
        (*M2C_FIELD(arg0, void (***)(void *, s32), 0x1A0))(arg0 + 0x1A0, 1);
    }
}
