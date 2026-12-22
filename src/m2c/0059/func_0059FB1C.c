#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003327B0();        /* extern */
M2C_UNK func_0033BE88(); /* extern */
extern void *D_00697214;
extern M2C_UNK D_006B30B0;
extern M2C_UNK D_0070F408;

void func_0059FB1C(void *arg0, s32 arg1) {
    u8 sp[0x20];
    func_003327B0(sp, &D_0070F408);
    func_0033BE88(arg0, sp, sp, 0);
    M2C_FIELD(arg0, s8 *, 0x74) = 0;
    M2C_FIELD(arg0, s32 *, 0x70) = 6;
    M2C_FIELD(arg0, s8 *, 0x75) = 0;
    M2C_FIELD(arg0, s8 *, 0x76) = 0;
    M2C_FIELD(arg0, s32 *, 0x6C) = arg1;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B30B0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    D_00697214 = arg0;
    M2C_FIELD(arg0, s16 *, 0x88) = -1;
    M2C_FIELD(arg0, s16 *, 0x8A) = -1;
    M2C_FIELD(arg0, s16 *, 0x8C) = -1;
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    M2C_FIELD(arg0, s16 *, 0x8E) = -1;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
}
