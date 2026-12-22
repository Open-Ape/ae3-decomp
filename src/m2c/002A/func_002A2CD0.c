#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268();                         /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                        /* extern */
M2C_UNK func_0038D4FC();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */

void func_002A2CD0(void *arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s0_2;
    M2C_UNK *temp_s0_3;
    M2C_UNK *temp_s0_4;
    M2C_UNK *temp_s0_5;
    M2C_UNK *temp_s0_6;
    M2C_UNK *temp_s0_7;
    s32 var_s3;
    void *var_s2;

    var_s2 = arg0;
    var_s3 = 7;
    do {
        func_0038D4FC(M2C_FIELD(var_s2, M2C_UNK **, 8));
        temp_s0 = M2C_FIELD(var_s2, M2C_UNK **, 8);
        var_s2 += 4;
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
        var_s3 -= 1;
    } while (var_s3 >= 0);
    func_0038D4FC(M2C_FIELD(arg0, M2C_UNK **, 0x1A0));
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK **, 0x1A0);
    if (temp_s0_2 != NULL) {
        func_0038D4FC(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    func_0038D4FC(M2C_FIELD(arg0, M2C_UNK **, 0x1A4));
    temp_s0_3 = M2C_FIELD(arg0, M2C_UNK **, 0x1A4);
    if (temp_s0_3 != NULL) {
        func_0038D4FC(temp_s0_3);
        func_0041A3B0(temp_s0_3);
    }
    func_0038D4FC(M2C_FIELD(arg0, M2C_UNK **, 0x1A8));
    temp_s0_4 = M2C_FIELD(arg0, M2C_UNK **, 0x1A8);
    if (temp_s0_4 != NULL) {
        func_0038D4FC(temp_s0_4);
        func_0041A3B0(temp_s0_4);
    }
    func_0038D4FC(M2C_FIELD(arg0, M2C_UNK **, 0x1C4));
    temp_s0_5 = M2C_FIELD(arg0, M2C_UNK **, 0x1C4);
    if (temp_s0_5 != NULL) {
        func_0038D4FC(temp_s0_5);
        func_0041A3B0(temp_s0_5);
    }
    func_0038D4FC(M2C_FIELD(arg0, M2C_UNK **, 0x1C8));
    temp_s0_6 = M2C_FIELD(arg0, M2C_UNK **, 0x1C8);
    if (temp_s0_6 != NULL) {
        func_0038D4FC(temp_s0_6);
        func_0041A3B0(temp_s0_6);
    }
    func_0038D4FC(M2C_FIELD(arg0, M2C_UNK **, 0x1CC));
    temp_s0_7 = M2C_FIELD(arg0, M2C_UNK **, 0x1CC);
    if (temp_s0_7 != NULL) {
        func_0038D4FC(temp_s0_7);
        func_0041A3B0(temp_s0_7);
    }
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 4)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 4)));
    }
}
