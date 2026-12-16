#include "common.h"
#include "m2c_macros.h"

void func_0031C628();
void * func_003327B0();
void func_0033BE88();
extern void *D_00697154;
extern M2C_UNK D_006B21A0;
extern M2C_UNK D_0070BD00;

void func_0058DECC(void *arg0, s32 arg1) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 var_t6;

    func_003327B0(sp, &D_0070BD00);
    func_0033BE88(arg0, sp, sp, 0);
    M2C_FIELD(arg0, s32 *, 0x6C) = arg1;
    M2C_FIELD(arg0, s32 *, 0x70) = 0xD;
    M2C_FIELD(arg0, _Bool *, 0x74) = 0;
    M2C_FIELD(arg0, _Bool *, 0x75) = 0;
    M2C_FIELD(arg0, _Bool *, 0x76) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B21A0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    M2C_FIELD(arg0, _Bool *, 0x80) = 0;
    func_0031C628(arg0 + 0x84, 2);
    M2C_FIELD(arg0, s128 *, 0xA0) = 0;
    M2C_FIELD(arg0, s128 *, 0xB0) = 0;
    M2C_FIELD(arg0, s16 *, 0xC8) = -1;
    M2C_FIELD(arg0, s16 *, 0xCA) = -1;
    var_t6 = 1;
    while (var_t6--) {}
    M2C_FIELD(arg0, _Bool *, 0x100) = 0;
    D_00697154 = arg0;
}
