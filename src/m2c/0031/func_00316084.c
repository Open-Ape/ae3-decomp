#include "common.h"
#include "m2c_macros.h"

void *_Znwj(M2C_UNK);                               /* extern */
extern M2C_UNK D_006B1580;

void *func_00316084(s32 arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = _Znwj(0x40);
    M2C_FIELD(temp_v0, s32 *, 4) = arg0;
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_v0, s8 *, 0x34) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B1580;
    M2C_FIELD(temp_v0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    return temp_v0;
}
