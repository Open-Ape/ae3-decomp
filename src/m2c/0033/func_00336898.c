#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165220(void *);                      /* extern */
M2C_UNK func_00349CB8(s32, M2C_UNK);                /* extern */

void func_00336898(void *arg0) {
    func_00349CB8(M2C_FIELD(arg0, s32 *, 0x6C) + 0x3D0, 0);
    func_00165220(arg0 + 0x84);
    M2C_FIELD(arg0, s8 *, 0x1D4) = 0;
}
