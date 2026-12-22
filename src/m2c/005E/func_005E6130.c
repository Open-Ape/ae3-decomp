#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944(s32);                         /* extern */
M2C_UNK func_0037D6B8(void *);                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B56B8;

void func_005E6130(void *arg0) {
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B56B8;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x12C);
    if (temp_t6 != 0) {
        func_0020B944(temp_t6);
    }
    func_0037D6B8(arg0 + 0x1D0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
}
