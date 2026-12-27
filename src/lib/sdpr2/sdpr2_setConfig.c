#include "common.h"
#include "m2c_macros.h"

extern s32 (*D_0069C0B8)(s32, s32);
extern s32 (**D_00746DF8)(s32, s32, s32, s32);
extern M2C_UNK D_00746E00;

void sdpr2_setConfig(void *arg0) {
    M2C_FIELD(&D_00746E00, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 0);
    M2C_FIELD(&D_00746E00, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(&D_00746E00, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(&D_00746E00, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 0xC);
    M2C_FIELD(&D_00746E00, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 0x10);
    M2C_FIELD(&D_00746E00, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(&D_00746E00, s32 *, 0x18) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(&D_00746E00, s32 *, 0x1C) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
}
