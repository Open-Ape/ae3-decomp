#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                          /* extern */
M2C_UNK func_0016525C();             /* extern */
s32 *func_0016533C();                         /* extern */
M2C_UNK func_002801EC();                    /* extern */
s32 func_00281870();                             /* extern */
s32 func_0028197C();                  /* extern */
M2C_UNK func_0035AB88();        /* extern */
M2C_UNK func_003622A8();                /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006E9C50;

void func_004FA85C(void *arg0) {
    u8 sp[0x20];
    M2C_UNK **temp_a0;
    s32 temp_s0;
    s32 var_s3;
    void *temp_s0_2;
    void *var_s1;

    var_s1 = arg0;
    var_s3 = 3;
    do {
        var_s3 -= 1;
        temp_s0 = func_00281870();
        func_0035AB88(sp, &D_006E9C50);
        func_002801EC(func_0028197C(temp_s0, sp), M2C_FIELD(var_s1, s32 *, 0xD8));
        M2C_FIELD(var_s1, s32 *, 0xD8) = 0;
        var_s1 += 4;
    } while (var_s3 >= 0);
    temp_a0 = M2C_FIELD(arg0, M2C_UNK ***, 0xC0);
    temp_s0_2 = arg0 + 0x140;
    if (temp_a0 != NULL) {
        func_0041A3B0(temp_a0);
    }
    if (func_001651E4(temp_s0_2) != 0) {
        *func_0016533C(temp_s0_2) = 0;
        func_0016525C(temp_s0_2, 1);
    }
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x144)) & 0xFF) {
        func_003622A8(M2C_FIELD(arg0, s32 *, 0x144), 1);
    }
    M2C_FIELD(arg0, s32 *, 0x144) = 0;
    M2C_FIELD(arg0, M2C_UNK ***, 0xC0) = NULL;
}
