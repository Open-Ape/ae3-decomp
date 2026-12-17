#include "common.h"
#include "m2c_macros.h"

void func_00104470(void *, s32);
void func_0010CD9C(void *);
void func_0020AF68(void *);

void func_004802C0(void *arg0) {
    s32 var_t6;
    void *var_s0;

    var_t6 = -1;
    var_s0 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x78) == 0) {
        if (!(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
            var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
        }
    }
    if (var_t6 != 1) {
        if (var_t6 >= 2) return;
        if (var_t6 != 0) return;
        M2C_FIELD(var_s0, s32 *, 0x21C) = 0;
        M2C_FIELD(var_s0, f32 *, 0x218) = 0.2f;
        M2C_FIELD(var_s0, f32 *, 0x220) = (f32) (-M2C_FIELD(var_s0, f32 *, 0x214) / 0.2f);
        func_0010CD9C(var_s0 + 0x130);
        func_00104470(var_s0, 1);
        M2C_FIELD(var_s0, f32 *, 0x6C) = (f32) 0.5f;

        return;
    } else {
        func_00104470(var_s0, 1);
        func_0020AF68(var_s0);
        return;
    }
}
