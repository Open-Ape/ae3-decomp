#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_005A7E64(void *, s128, s32);
void func_005A99B0(void *, s32);
extern M2C_UNK D_006B3548;
extern s128 D_00710630;
typedef struct { s32 a, b; } StatePair;
extern const StatePair D_00710640;
extern M2C_UNK D_00710648;

void *func_0033E158(s32 arg0) {
    void *temp_v0;

#ifdef VERSION_SCPS_15096
    temp_v0 = _Znwj(0x50);
#else
    temp_v0 = _Znwj(0x60);
#endif
    func_005A7E64(temp_v0, D_00710630, arg0);
    M2C_FIELD(temp_v0, s32 *, 0x34) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x40) = 0;
    M2C_FIELD(temp_v0, StatePair *, 0x2C) = D_00710640;

    M2C_FIELD(temp_v0, s32 *, 0x44) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x49) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0x38) = &D_00710648;
    M2C_FIELD(temp_v0, s32 *, 0x3C) = 0x1B;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B3548;
#ifndef VERSION_SCPS_15096
    func_005A99B0(temp_v0 + 0x4C, (s32)temp_v0);
#endif
    return temp_v0;
}
