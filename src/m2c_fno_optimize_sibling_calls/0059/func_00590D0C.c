/* matching device: -fno-optimize-sibling-calls for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void func_0031ADC4(M2C_UNK *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
s32 func_00343800();
void * func_00344DA0();
f32 func_00344DC4();
s32 func_00350F54();
extern M2C_UNK D_0070C458;

void func_00590D0C(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    M2C_UNK *var_s0;
    void *temp_t6;
    void *var_s1;
    void *var_s2;

    var_s2 = arg0;
    var_s1 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(var_s1, s32 *, 0x8B8) = 0;
    if (M2C_FIELD(arg0, _Bool *, 0x199) != 0) {
        if (func_00343800(var_s1) == 0) {
            var_s0 = (M2C_UNK *)(sp + 0x30);
            func_0031ADC4(var_s0, 1.0f, func_00344DC4(var_s1));
            func_00350F54(sp, &D_0070C458, var_s0);
            temp_t6 = M2C_FIELD(func_0031AF8C(func_00344DA0(var_s1), sp, 0, 1.0f), void **, 0x140);
            M2C_FIELD(var_s2, _Bool *, 0x199) = 0U;
            M2C_FIELD(temp_t6, s32 *, 0x40) = 1;
        }
    }
}
