#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
extern M2C_UNK D_006ADA28;

void func_00207A78(s32 arg0) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0xC);
    M2C_FIELD(temp_v0, s32 *, 4) = arg0;
    M2C_FIELD(temp_v0, s8 *, 8) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006ADA28;
}
