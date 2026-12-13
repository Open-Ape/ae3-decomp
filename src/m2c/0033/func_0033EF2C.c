#include "common.h"
#include "m2c_macros.h"

s32 _Znwj(M2C_UNK);                                 /* extern */
M2C_UNK func_00342058(s32, void *, s128, s128);     /* extern */
extern M2C_UNK D_006B37E0;
extern M2C_UNK D_006B37F0;
extern M2C_UNK D_006B3848;

void func_0033EF2C(void *arg0, void *arg1, s128 arg2, s128 arg3) {
    s32 temp_v0;

    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, void **, 8) = arg0;
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, void **, 0x10) = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B37E0;
    M2C_FIELD(arg0, M2C_UNK **, 4) = &D_006B3848;
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, M2C_UNK **, 0xC) = &D_006B37F0;
    temp_v0 = _Znwj(0x960);
    func_00342058(temp_v0, arg0, arg2, arg3);
    M2C_FIELD(arg0, s32 *, 0x40) = temp_v0;
}
