#include "common.h"
#include "m2c_macros.h"

void free(M2C_UNK *);

/* Removes one number from the list of touched segments and returns the place after it. */
M2C_UNK **list_erase_ForceTouch(M2C_UNK **arg0, s32 arg1, M2C_UNK ***arg2) {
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
