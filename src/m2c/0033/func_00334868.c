#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
void func_0033BE88();
extern M2C_UNK D_006B2DE8;

void *func_00334868(s32 arg0) {
    s128 sp[2];
    void *temp_v0;

    temp_v0 = _Znwj(0x80);
    sp[0] = 0;
    sp[1] = 0;
    func_0033BE88(temp_v0, sp, sp, 0);
    M2C_FIELD(temp_v0, s32 *, 0x6C) = arg0;
    M2C_FIELD(temp_v0, s32 *, 0x70) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B2DE8;
    M2C_FIELD(temp_v0, s8 *, 0x74) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x75) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x76) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x78) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x7C) = 0;
    return temp_v0;
}
