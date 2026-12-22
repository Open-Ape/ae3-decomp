#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK func_0038D4FC();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */

void func_00536254(void *arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **temp_t7;
    M2C_UNK **temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK ***, 0);
    if (temp_t7 != NULL) {
        func_0038D4FC(temp_t7);
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
        M2C_FIELD(arg0, M2C_UNK ***, 0) = NULL;
    }
    temp_t7_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x20);
    if (temp_t7_2 != NULL) {
        func_0038D4FC(temp_t7_2);
        temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x20);
        if (temp_s0_2 != NULL) {
            func_0038D4FC(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
        M2C_FIELD(arg0, M2C_UNK ***, 0x20) = NULL;
    }
}
