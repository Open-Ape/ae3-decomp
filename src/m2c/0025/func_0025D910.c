#include "common.h"
#include "m2c_macros.h"
void *func_00252CD8(void *, s32, s32);
void **func_00252E1C(void);
void func_0026E704();
void func_0026E7D8();
s32 func_0026E8F0();
s32 func_0026E914();
void Octaword_fromText(s128 *, const u8 *);
extern u8 D_006EBD60;

s128 *func_0025D910(s128 *arg0, s32 *arg1, s32 arg2, s32 arg3) {
    /* matching device: align the temporary for quadword accesses. */
    u8 sp[16] __attribute__((aligned(16)));
    s128 *var_s3;
    s32 *var_s1;
    s32 *var_s2;
    s32 temp_a2;
    void *temp_v0;
    void *var_s0;
    s32 var_s4;
    void *temp_v0_2;

    temp_a2 = arg2 * 4;
    s32 *base = arg1 + 2;

    /* matching device: add the index offset before the field base. */
    var_s1 = (s32 *)(temp_a2 + (u32)base);
    var_s2 = arg1;
    var_s3 = arg0;
    var_s4 = arg3;
    if (*var_s1 != -1) {
        temp_v0 = func_00252E1C();
        var_s0 = temp_v0;
        if (func_00252CD8(temp_v0, *var_s2, *var_s1) != 0) {
            func_0026E704(sp, func_00252CD8(var_s0, *var_s2, *var_s1));

            if (func_0026E8F0(sp) >= (var_s4 + 1)) {
                temp_v0_2 = (void *)func_0026E914(sp, var_s4);
                M2C_FIELD(var_s3, s128 *, 0) = M2C_FIELD(temp_v0_2, s128 *, 0);
                M2C_FIELD(var_s3, s128 *, 0x10) = (s128) M2C_FIELD(temp_v0_2, s128 *, 0x10);
                func_0026E7D8(sp);
            } else {
                func_0026E7D8(sp);
                goto block_6;
            }
        } else {
            goto block_6;
        }
    } else {
block_6:
        Octaword_fromText(var_s3, &D_006EBD60);
    }
    return var_s3;
}
