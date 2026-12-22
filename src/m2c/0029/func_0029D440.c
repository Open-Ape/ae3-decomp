#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_00288530();                     /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0038BE74();                   /* extern */
M2C_UNK func_0038D4FC();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_00536254();                  /* extern */
extern M2C_UNK D_00692560;
extern s32 D_00692590;
extern s32 D_00692598;
extern s32 D_006925A0;
extern M2C_UNK **D_006925A4;
extern M2C_UNK **D_006925A8;
extern M2C_UNK **D_006925AC;
extern M2C_UNK **D_006925B0;
extern M2C_UNK **D_006925B4;
extern s8 D_0073FE44;

void func_0029D440(void) {
    M2C_UNK **temp_s0_3;
    M2C_UNK **temp_s1;
    M2C_UNK **temp_s1_2;
    M2C_UNK **temp_s1_3;
    M2C_UNK **temp_s1_4;
    M2C_UNK *temp_a0;
    M2C_UNK *temp_a0_2;
    M2C_UNK *temp_a0_3;
    M2C_UNK *temp_a0_4;
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s0_2;
    M2C_UNK *temp_s0_4;
    M2C_UNK *temp_s0_5;

    if (func_0037052C(D_00692590) & 0xFF) {
        func_001F0268(func_003704E8(D_00692590));
    }
    if (func_0037052C(D_00692598) & 0xFF) {
        func_001F0268(func_003704E8(D_00692598));
    }
    if (func_0037052C(D_006925A0) & 0xFF) {
        func_001F0268(func_003704E8(D_006925A0));
    }
    func_0038BE74(&D_00692560);
    D_0073FE44 = 0;
    temp_s1 = D_006925A4;
    if (temp_s1 != NULL) {
        temp_a0 = *temp_s1;
        if (temp_a0 != NULL) {
            func_0038D4FC((M2C_UNK **) temp_a0);
            temp_s0 = *temp_s1;
            if (temp_s0 != NULL) {
                func_0038D4FC((M2C_UNK **) temp_s0);
                func_0041A3B0((M2C_UNK **) temp_s0);
            }
            *temp_s1 = NULL;
        }
        func_0041A3B0(temp_s1);
    }
    temp_s1_2 = D_006925A8;
    if (temp_s1_2 != NULL) {
        temp_a0_2 = *temp_s1_2;
        if (temp_a0_2 != NULL) {
            func_0038D4FC((M2C_UNK **) temp_a0_2);
            temp_s0_2 = *temp_s1_2;
            if (temp_s0_2 != NULL) {
                func_0038D4FC((M2C_UNK **) temp_s0_2);
                func_0041A3B0((M2C_UNK **) temp_s0_2);
            }
            *temp_s1_2 = NULL;
        }
        func_0041A3B0(temp_s1_2);
    }
    temp_s0_3 = D_006925AC;
    if (temp_s0_3 != NULL) {
        func_00536254(temp_s0_3);
        func_0041A3B0(temp_s0_3);
    }
    temp_s1_3 = D_006925B0;
    if (temp_s1_3 != NULL) {
        temp_a0_3 = *temp_s1_3;
        if (temp_a0_3 != NULL) {
            func_0038D4FC((M2C_UNK **) temp_a0_3);
            temp_s0_4 = *temp_s1_3;
            if (temp_s0_4 != NULL) {
                func_0038D4FC((M2C_UNK **) temp_s0_4);
                func_0041A3B0((M2C_UNK **) temp_s0_4);
            }
            *temp_s1_3 = NULL;
        }
        func_0041A3B0(temp_s1_3);
    }
    temp_s1_4 = D_006925B4;
    if (temp_s1_4 != NULL) {
        temp_a0_4 = *temp_s1_4;
        if (temp_a0_4 != NULL) {
            func_0038D4FC((M2C_UNK **) temp_a0_4);
            temp_s0_5 = *temp_s1_4;
            if (temp_s0_5 != NULL) {
                func_0038D4FC((M2C_UNK **) temp_s0_5);
                func_0041A3B0((M2C_UNK **) temp_s0_5);
            }
            *temp_s1_4 = NULL;
        }
        func_0041A3B0(temp_s1_4);
    }
    func_00288530(8);
}
