#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00254FF0(M2C_UNK **);                  /* extern */
M2C_UNK func_0036EE10();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006AE580;

void func_004EE038(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE580;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x30);
    if (temp_s0 != NULL) {
        func_00254FF0(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_0036EE10();
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5AE8;
    func_0041A3B0(arg0);
}
