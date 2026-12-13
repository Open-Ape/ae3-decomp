#include "common.h"
#include "m2c_macros.h"

void *_Znwj(M2C_UNK);                               /* extern */
M2C_UNK func_0032593C(void *, s128, s32);           /* extern */
extern M2C_UNK D_006B2DC0;
extern s128 D_0070E720;
extern M2C_UNK D_0070E730;

void *func_003347C8(s32 arg0) {
    void *temp_v0;

    temp_v0 = _Znwj(0x170);
    func_0032593C(temp_v0, D_0070E720, arg0);
    M2C_FIELD(temp_v0, s32 *, 0x168) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B2DC0;
    M2C_FIELD(temp_v0, f32 *, 0x124) = 2.0f;
    M2C_FIELD(temp_v0, s32 *, 0x154) = 3;
    M2C_FIELD(temp_v0, M2C_UNK **, 0x158) = &D_0070E730;
    M2C_FIELD(temp_v0, s32 *, 0x15C) = 1;
    M2C_FIELD(temp_v0, f32 *, 0xF8) = 40.0f;
    M2C_FIELD(temp_v0, s32 *, 0xB4) = 0x34;
    return temp_v0;
}
