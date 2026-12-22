#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0049F108(M2C_UNK **);                  /* extern */
M2C_UNK func_0049F1BC(M2C_UNK **);                  /* extern */

void func_00166330(void *arg0) {
    M2C_UNK **temp_s0;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 4);
    if (temp_s0 != NULL) {
        func_0049F108(temp_s0);
        func_0049F1BC(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK ***, 4) = NULL;
}
