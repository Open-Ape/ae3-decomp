#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00377784(s32);                         /* extern */
M2C_UNK func_003777C4();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B5150;

void func_005DD188(M2C_UNK **arg0) {
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B5150;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x110);
    if (temp_t6 != 0) {
        func_00377784(temp_t6);
        M2C_FIELD(arg0, s32 *, 0x110) = 0;
    }
    func_003777C4();
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(arg0);
}
