#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D4FC();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern void *D_00693CDC;

void func_002D3644(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **temp_s0_3;
    M2C_UNK **temp_t7;
    M2C_UNK **temp_t7_2;
    M2C_UNK **temp_t7_3;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK ***, 0xD4);
    if (temp_t7 != NULL) {
        func_0038D4FC(temp_t7);
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0xD4);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
    }
    temp_t7_2 = M2C_FIELD(arg0, M2C_UNK ***, 0xD8);
    if (temp_t7_2 != NULL) {
        func_0038D4FC(temp_t7_2);
        temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0xD8);
        if (temp_s0_2 != NULL) {
            func_0038D4FC(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
    }
    temp_t7_3 = M2C_FIELD(arg0, M2C_UNK ***, 0xDC);
    if (temp_t7_3 != NULL) {
        func_0038D4FC(temp_t7_3);
        temp_s0_3 = M2C_FIELD(arg0, M2C_UNK ***, 0xDC);
        if (temp_s0_3 != NULL) {
            func_0038D4FC(temp_s0_3);
            func_0041A3B0(temp_s0_3);
        }
    }
    D_00693CDC = NULL;
    func_0041A3B0(arg0);
}
