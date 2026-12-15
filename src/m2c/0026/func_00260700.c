#include "common.h"
#include "m2c_macros.h"

void func_00512334();
void func_00512438();

void func_00260700(void *arg0, void *arg1, void *arg2, void *arg3, s32 arg4) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s8 sp10;

    sp10 = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = arg4;
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x70) = (s128) M2C_FIELD(arg3, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x80) = (s128) M2C_FIELD(arg3, s128 *, 0x10);
    func_00512334(arg0 + 0x90, &sp10);
    func_00512438(arg0 + 0xA0, sp);
    M2C_FIELD(arg0, s8 *, 0xA4) = 0;
    M2C_FIELD(arg0, s8 *, 0xA5) = 0;
    M2C_FIELD(arg0, s8 *, 0xA6) = 0;
    M2C_FIELD(arg0, s16 *, 0xA8) = -1;
    M2C_FIELD(arg0, s16 *, 0xAA) = -1;
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
    M2C_FIELD(arg0, s8 *, 0xAD) = 0;
    M2C_FIELD(arg0, s8 *, 0xAE) = 0;
    M2C_FIELD(arg0, s8 *, 0xAF) = 0;
    M2C_FIELD(arg0, s8 *, 0xB0) = 0;
    M2C_FIELD(arg0, s8 *, 0xB1) = 0;
    M2C_FIELD(arg0, s8 *, 0xB2) = 0;
    M2C_FIELD(arg0, s8 *, 0xB3) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4) = 0;
}
