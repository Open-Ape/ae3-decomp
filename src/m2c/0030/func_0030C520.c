#include "common.h"
#include "m2c_macros.h"

void *_Znwj(M2C_UNK);                               /* extern */
extern M2C_UNK D_006B0B40;

void *func_0030C520(s32 arg0, s128 arg1, u8 arg2) {
    void *temp_v0;

    temp_v0 = _Znwj(0x40);
    M2C_FIELD(temp_v0, s32 *, 4) = arg0;
    M2C_FIELD(temp_v0, s8 *, 0x30) = (s8) (arg2 & 0xFF);
    M2C_FIELD(temp_v0, s128 *, 0x20) = arg1;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B0B40;
    M2C_FIELD(temp_v0, s32 *, 0x38) = 0;
    return temp_v0;
}
