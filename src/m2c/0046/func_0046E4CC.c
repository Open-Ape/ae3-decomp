#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();                            /* extern */
M2C_UNK func_0010CD9C(void *);                      /* extern */
M2C_UNK func_00275BC4(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */

void func_0046E4CC(void *arg0) {
    M2C_UNK **temp_s0;

    func_00103DD8(arg0);
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x590);
    if (temp_s0 != NULL) {
        func_00275BC4(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x590) = NULL;
    func_0010CD9C(M2C_FIELD(arg0, s32 *, 0x5F0) + 0x28B0);
}
