#include "common.h"
#include "m2c_macros.h"
void func_0031AD24(void *, s32);
void func_0031AE68(void *, void *, void *);
void *func_0031AF8C(void *, void *, M2C_UNK, f32);
void *func_0031B15C(void *);

/* matching device: delay scheduling until after register allocation. */
void func_00596A34(void *arg0, u8 arg1) {
    s128 result[3], key[3], param[1];
    s32 enabled;
    /* matching device: pin source to its original register. */
    register void *source asm("t6");

    enabled = arg1 & 0xFF;
    if (enabled != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x344) == 0) {
            source = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0);

            key[0] = M2C_FIELD(source, s128 *, 0);
            key[1] = M2C_FIELD(source, s128 *, 0x10);
            func_0031AD24(param, enabled);
            func_0031AE68(result, key, param);
            func_0031AF8C(
                func_0031B15C(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 4), void **, 8)),
                result, 5, 2.0f);
            M2C_FIELD(arg0, _Bool *, 0x344) = 1U;
        }
    } else {
        M2C_FIELD(arg0, _Bool *, 0x344) = 0U;
        M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 4), void **, 8), void **,
                            0x148),
                  s32 *, 0x34) = 0;
    }
}
