#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();                            /* extern */
M2C_UNK func_0010B094(void *, M2C_UNK);             /* extern */
M2C_UNK func_0010CD9C(void *);                      /* extern */
M2C_UNK func_00275BC4(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */

void func_004783D0(void *arg0) {
    M2C_UNK **temp_s0;

    func_00103DD8(arg0);
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x130);
    if (temp_s0 != NULL) {
        func_00275BC4(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_0010CD9C(arg0 + 0x1F20);
    func_0010CD9C(arg0 + 0x360);
    func_0010B094(arg0 + 0x200, 0);
    M2C_FIELD(arg0, M2C_UNK ***, 0x130) = NULL;
}
