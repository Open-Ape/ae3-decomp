#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00351358();                  /* extern */

s32 func_005AC120(M2C_UNK **arg0) {
    s32 temp_s1;

    temp_s1 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), void **, 4), s32 *, 0x10);
    if ((M2C_FIELD(arg0, u8 *, 0x6C) != 0) && (temp_s1 != 1)) {
        M2C_FIELD(arg0, u8 *, 0x6C) = 0U;
        func_00351358(arg0);
    }
    if ((M2C_FIELD(arg0, u8 *, 0x6D) != 0) && (temp_s1 != 2)) {
        M2C_FIELD(arg0, u8 *, 0x6D) = 0U;
        func_00351358(arg0);
    }
    return 0;
}
