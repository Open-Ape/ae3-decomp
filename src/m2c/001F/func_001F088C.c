#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK func_004CF090();                  /* extern */
void func_004CF610(void *, void *);
extern M2C_UNK D_006AD730;
extern M2C_UNK D_006DC4D0;

void func_001F088C(void *arg0, s32 arg1) {
    u8 sp[0x10];
    M2C_UNK **temp_v0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD730;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0x64;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0x64;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x64;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0x64;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    temp_v0 = func_0041B800(4);
    func_004CF610(temp_v0, sp);
    M2C_FIELD(arg0, M2C_UNK ***, 4) = temp_v0;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &D_006DC4D0;
    func_004CF090(temp_v0);
    M2C_FIELD(arg0, s32 *, 0x30) = arg1;
    M2C_FIELD(arg0, s32 *, 8) = 0x80;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
}
