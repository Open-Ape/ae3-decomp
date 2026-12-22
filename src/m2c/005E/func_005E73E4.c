#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944(s32);                         /* extern */
M2C_UNK func_00378B88(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B5718;

void func_005E73E4(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B5718;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x1D8);
    if (temp_t6 != 0) {
        func_0020B944(temp_t6);
    }
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x1E0);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(arg0);
}
