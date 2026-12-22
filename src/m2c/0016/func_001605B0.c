#include "common.h"
#include "m2c_macros.h"

void func_00160918();                     /* static */
extern M2C_UNK D_006A5DC0;

void func_001605B0(void *arg0, void *arg1, s32 arg2) {
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5DC0;
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    func_00160918(arg0 + 0x30);
    M2C_FIELD(arg0, s32 *, 0x48) = arg2;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
}
