#include "common.h"
#include "m2c_macros.h"

void *operator_new(s32);
extern s32 monkey_BailoutProcess_vtable;

void *monkeyProcess_createBailout(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    void *p = operator_new(0x20);
    M2C_FIELD(p, s32 *, 4) = arg0;
    M2C_FIELD(p, u8 *, 0x1C) = arg4;
    M2C_FIELD(p, s32 *, 0x10) = arg1;
    M2C_FIELD(p, s32 *, 0x14) = arg2;
    M2C_FIELD(p, s32 *, 0x18) = arg3;
    M2C_FIELD(p, s32 **, 0) = &monkey_BailoutProcess_vtable;
    M2C_FIELD(p, s32 *, 0xC) = 0;
    M2C_FIELD(p, s32 *, 8) = 0;
    return p;
}
