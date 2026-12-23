#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020C0F8(f32, f32, f32, f32);
void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
s32 func_00343800();
void *func_00344DA0();
void func_00345520(M2C_UNK *, f32);
M2C_UNK func_00348C5C();
void func_00349B50();
M2C_UNK func_00349EC8(M2C_UNK *, M2C_UNK, f32);
s32 func_00350F54();
s32 func_00351218();
s32 func_005AC7DC();
extern M2C_UNK D_00710C30;
extern M2C_UNK D_00710CF0;
typedef struct { s32 first, second; } State;
extern const State D_00710D88;

s32 func_005AC5D0(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    f32 parameters[3];
    f32 *var_s0;
    M2C_UNK *var_s1;
    M2C_UNK *var_s3;
    f32 temp_f0;
    s32 var_t6;
    void *var_s2;

    var_t6 = 0;
    var_s2 = arg0;
    var_s1 = M2C_FIELD(arg0, M2C_UNK **, 0x20);
    if (M2C_FIELD(arg0, u8 *, 0x45) != 0) {
        var_t6 = M2C_FIELD(var_s2, u8 *, 0x2A) == 0;
    }
    temp_f0 = M2C_FIELD(var_s2, f32 *, 0x40) + -8.0f;
    M2C_FIELD(var_s2, f32 *, 0x40) = temp_f0;
    M2C_FIELD(var_s1, f32 *, 0x24C) = temp_f0;
    M2C_FIELD(var_s1, f32 *, 0x254) = temp_f0;
    M2C_FIELD(var_s1, f32 *, 0x250) = temp_f0;
    M2C_FIELD(var_s1, f32 *, 0x244) = 0;
    M2C_FIELD(var_s1, f32 *, 0x240) = 0;
    if (var_t6 == 0) {
        if (func_00343800(var_s1) == 0) {
            var_s0 = parameters;
            var_s3 = (void *)var_s1 + 0x3D0;
            func_0031ADC4(var_s0, 1.0f, 31.0f);
            func_00350F54(sp, &D_00710C30, var_s0);
            M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(var_s1), sp, 2, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
            func_00348C5C(var_s3, 4);
            if (M2C_FIELD(var_s2, u8 *, 0x46) == 0) {
                M2C_FIELD(var_s1, s32 *, 0x840) = 0x20;
                func_00345520(var_s1, -234.0f);
                func_0020C0F8(0.6f, 2.0f, 0.5f, 0.0f);
                func_00349B50(var_s3, &D_00710CF0);
                func_00349EC8(var_s3, 0x10, 1.0f);
            }
            M2C_FIELD(var_s2, State *, 0x2C) = D_00710D88;
            return func_00351218(var_s2);
        } else {
            goto block_8;
        }
    } else {
block_8:
        return func_005AC7DC(var_s2);
    }
}
