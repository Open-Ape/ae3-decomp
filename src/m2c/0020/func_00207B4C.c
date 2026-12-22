#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
void *func_004D60D0();                              /* extern */
extern M2C_UNK D_006AD9E0;

M2C_UNK **func_00207B4C(s32 arg0) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0x10);
    M2C_FIELD(temp_v0, s32 *, 4) = arg0;
    M2C_FIELD(temp_v0, s8 *, 0xC) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006AD9E0;
    M2C_FIELD(temp_v0, s32 *, 8) = (s32) M2C_FIELD(func_004D60D0(), s32 *, 0xA4);
    return temp_v0;
}
