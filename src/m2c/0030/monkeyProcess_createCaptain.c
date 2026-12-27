#include "common.h"
#include "m2c_macros.h"

void *operator_new(s32);
extern s32 monkey_CaptainProcess_vtable;

void *monkeyProcess_createCaptain(s32 arg0) {
    void *p = operator_new(0x30);
    M2C_FIELD(p, s32 *, 4) = arg0;
    M2C_FIELD(p, u8 *, 0x20) = 0;
    M2C_FIELD(p, s32 *, 8) = 0;
    M2C_FIELD(p, s32 *, 0xC) = 0;
    M2C_FIELD(p, s32 **, 0) = &monkey_CaptainProcess_vtable;
    return p;
}
