#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
M2C_UNK func_0032593C(void *, s128, s32);
extern M2C_UNK D_006B1B28;
extern s128 D_00709990;

void *func_00323094(s32 arg0, u8 arg1) {
    void *temp_v0;

    temp_v0 = _Znwj(0x180);
    func_0032593C(temp_v0, D_00709990, arg0);
    M2C_FIELD(temp_v0, s8 *, 0x170) = (s8) (arg1);
    M2C_FIELD(temp_v0, s32 *, 0x168) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B1B28;
    M2C_FIELD(temp_v0, s32 *, 0x16C) = 0;
    M2C_FIELD(temp_v0, f32 *, 0x124) = 2.0f;
    return temp_v0;
}
