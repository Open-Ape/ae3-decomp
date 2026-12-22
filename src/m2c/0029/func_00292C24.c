#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038BE74();                   /* extern */
M2C_UNK func_0038D4FC();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
extern M2C_UNK D_00692010;
extern M2C_UNK *D_00692020;
extern M2C_UNK *D_00692024;
extern M2C_UNK *D_00692028;
extern M2C_UNK *D_0069202C;

void func_00292C24(void) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s0_2;
    M2C_UNK *temp_s0_3;
    M2C_UNK *temp_s0_4;
    M2C_UNK *temp_s0_5;
    M2C_UNK *temp_s1;
    M2C_UNK *temp_s1_2;
    M2C_UNK *temp_s1_3;
    M2C_UNK *temp_s1_4;

    temp_s1 = D_00692020;
    if (temp_s1 != NULL) {
        func_0038D4FC(*temp_s1);
        temp_s0 = *temp_s1;
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
        func_0041A3B0(temp_s1);
    }
    temp_s1_2 = D_00692028;
    if (temp_s1_2 != NULL) {
        func_0038D4FC(*temp_s1_2);
        temp_s0_2 = *temp_s1_2;
        if (temp_s0_2 != NULL) {
            func_0038D4FC(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
        func_0041A3B0(temp_s1_2);
    }
    temp_s1_3 = D_00692024;
    if (temp_s1_3 != NULL) {
        func_0038D4FC(M2C_FIELD(temp_s1_3, M2C_UNK **, 0));
        temp_s0_3 = M2C_FIELD(temp_s1_3, M2C_UNK **, 0);
        if (temp_s0_3 != NULL) {
            func_0038D4FC(temp_s0_3);
            func_0041A3B0(temp_s0_3);
        }
        func_0038D4FC(M2C_FIELD(temp_s1_3, M2C_UNK **, 0xC));
        temp_s0_4 = M2C_FIELD(temp_s1_3, M2C_UNK **, 0xC);
        if (temp_s0_4 != NULL) {
            func_0038D4FC(temp_s0_4);
            func_0041A3B0(temp_s0_4);
        }
        func_0041A3B0(temp_s1_3);
    }
    temp_s1_4 = D_0069202C;
    if (temp_s1_4 != NULL) {
        func_0038D4FC(*temp_s1_4);
        temp_s0_5 = *temp_s1_4;
        if (temp_s0_5 != NULL) {
            func_0038D4FC(temp_s0_5);
            func_0041A3B0(temp_s0_5);
        }
        func_0041A3B0(temp_s1_4);
    }
    func_0038BE74(&D_00692010);
}
