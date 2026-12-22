#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(M2C_UNK *);                            /* extern */

M2C_UNK **func_005DBD3C(M2C_UNK **arg0, s32 arg1, M2C_UNK ***arg2) {
    M2C_UNK **temp_t7_2;
    M2C_UNK **var_s1;
    M2C_UNK *temp_t7;
    M2C_UNK *var_s0;

    temp_t7 = *arg2;
    var_s1 = arg0;
    var_s0 = M2C_FIELD(temp_t7, M2C_UNK **, 0);
    temp_t7_2 = M2C_FIELD(temp_t7, M2C_UNK ***, 4);
    *temp_t7_2 = var_s0;
    M2C_FIELD(var_s0, M2C_UNK ***, 4) = temp_t7_2;
    free(temp_t7);
    *var_s1 = var_s0;
    return var_s1;
}
