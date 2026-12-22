#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
void *func_004D60D0();                              /* extern */
extern M2C_UNK D_006AD998;

M2C_UNK **func_00207C44(s32 arg0) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0x14);
    M2C_FIELD(temp_v0, s32 *, 4) = arg0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006AD998;
    M2C_FIELD(temp_v0, s8 *, 0x10) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = (s32) M2C_FIELD(func_004D60D0(), s32 *, 0xAC);
    return temp_v0;
}
