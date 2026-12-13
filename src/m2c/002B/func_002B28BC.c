#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268(s32);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
M2C_UNK func_0038D4FC(M2C_UNK **);
M2C_UNK func_0041A3B0(M2C_UNK **);
extern s32 D_00692658[];

void func_002B28BC(s32 arg0) {
    M2C_UNK ***temp_s1;
    M2C_UNK **temp_s0_2;
    s32 *temp_s0;
    s32 var_s2;

    var_s2 = 0;
    do {
        temp_s1 = (M2C_UNK ***)((var_s2 * 4) + arg0);
        temp_s0 = &D_00692658[var_s2];
        var_s2 += 1;
        if (func_0037052C(*temp_s0) & 0xFF) {
            func_001F0268(func_003704E8(*temp_s0));
        }
        func_0038D4FC(*temp_s1);
        temp_s0_2 = *temp_s1;
        if (temp_s0_2 != NULL) {
            func_0038D4FC(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
    } while (var_s2 < 5);
}
