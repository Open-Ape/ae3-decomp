#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_0038D4FC();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern void *D_00693A1C;

void func_002C29E4(M2C_UNK **arg0) {
    M2C_UNK **temp_a0;
    M2C_UNK **temp_a0_2;
    M2C_UNK **temp_a0_3;
    M2C_UNK **temp_a0_4;
    M2C_UNK **temp_a0_5;
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **temp_s0_3;
    M2C_UNK **temp_s0_4;
    M2C_UNK **temp_s0_5;

    temp_a0 = M2C_FIELD(arg0, M2C_UNK ***, 0x2A0);
    if (temp_a0 != NULL) {
        func_0038D4FC(temp_a0);
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x2A0);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
    }
    temp_a0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x2A4);
    if (temp_a0_2 != NULL) {
        func_0038D4FC(temp_a0_2);
        temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x2A4);
        if (temp_s0_2 != NULL) {
            func_0038D4FC(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
    }
    temp_a0_3 = M2C_FIELD(arg0, M2C_UNK ***, 0x2A8);
    if (temp_a0_3 != NULL) {
        func_0038D4FC(temp_a0_3);
        temp_s0_3 = M2C_FIELD(arg0, M2C_UNK ***, 0x2A8);
        if (temp_s0_3 != NULL) {
            func_0038D4FC(temp_s0_3);
            func_0041A3B0(temp_s0_3);
        }
    }
    temp_a0_4 = M2C_FIELD(arg0, M2C_UNK ***, 0x2AC);
    if (temp_a0_4 != NULL) {
        func_0038D4FC(temp_a0_4);
        temp_s0_4 = M2C_FIELD(arg0, M2C_UNK ***, 0x2AC);
        if (temp_s0_4 != NULL) {
            func_0038D4FC(temp_s0_4);
            func_0041A3B0(temp_s0_4);
        }
    }
    temp_a0_5 = M2C_FIELD(arg0, M2C_UNK ***, 0x2B0);
    if (temp_a0_5 != NULL) {
        func_0038D4FC(temp_a0_5);
        temp_s0_5 = M2C_FIELD(arg0, M2C_UNK ***, 0x2B0);
        if (temp_s0_5 != NULL) {
            func_0038D4FC(temp_s0_5);
            func_0041A3B0(temp_s0_5);
        }
    }
    func_00288530(4);
    D_00693A1C = NULL;
    func_0041A3B0(arg0);
}
