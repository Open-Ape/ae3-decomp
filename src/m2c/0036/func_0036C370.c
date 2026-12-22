#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003D6B78(s32);                         /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B40C8;

void func_0036C370(M2C_UNK **arg0) {
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B40C8;
    temp_t6 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t6 != 0) {
        func_003D6B78(temp_t6);
    }
    func_0041A3B0(arg0);
}
