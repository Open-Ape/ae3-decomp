#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AF6B8;

void func_0027EB8C(void *arg0, void *arg1, void *arg2, void *arg3) {
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AF6B8;
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x40) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x60) = (s128) M2C_FIELD(arg3, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x70) = (s128) M2C_FIELD(arg3, s128 *, 0x10);
}
