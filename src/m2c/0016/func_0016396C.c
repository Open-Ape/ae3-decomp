#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0049E720(M2C_UNK **);                  /* extern */
M2C_UNK func_0049E94C(M2C_UNK **);                  /* extern */

void func_0016396C(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_t7;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK ***, 0x124);
    if (temp_t7 != NULL) {
        func_0041A3B0(temp_t7);
        M2C_FIELD(arg0, M2C_UNK ***, 0x124) = NULL;
    }
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x120);
    if (temp_s0 != NULL) {
        func_0049E720(temp_s0);
        func_0049E94C(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
