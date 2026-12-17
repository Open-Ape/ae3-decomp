#include "common.h"
#include "m2c_macros.h"
s32 func_00325E2C();
void *func_00326030(s32);
void func_00345570(void *, f32);
void func_00345610(void *, f32, f32, f32, f32);
s32 func_00351218();
extern const s32 D_00710B38[2];

s32 func_005AAC54(void *arg0) {
    s32 temp_t7;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    if (func_00325E2C(temp_s0) != 0) {
        return (s32)func_00326030((s32)temp_s0);
    }
    func_00345570(temp_s0, 0.8f);
    f32 zero = 0.0f;
    M2C_FIELD(temp_s0, f32 *, 0x24C) = zero;
    M2C_FIELD(temp_s0, f32 *, 0x254) = zero;
    M2C_FIELD(temp_s0, f32 *, 0x250) = zero;
    M2C_FIELD(temp_s0, f32 *, 0x244) = zero;
    M2C_FIELD(temp_s0, f32 *, 0x240) = zero;
    func_00345610(temp_s0, 0.08726645f, 0.03f, 10.0f, 0.25f);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x34) - 1;
    M2C_FIELD(arg0, s32 *, 0x34) = temp_t7;
    if (temp_t7 == 0) {
        M2C_FIELD(arg0, s32 *, 0x2C) = (s32) D_00710B38[0];
        M2C_FIELD(arg0, s32 *, 0x30) = (s32) D_00710B38[1];
        return func_00351218(arg0);
    }
    return 0;
}
