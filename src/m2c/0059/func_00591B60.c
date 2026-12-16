#include "common.h"
#include "m2c_macros.h"

M2C_UNK **_Znwj(M2C_UNK);
void func_003235D4(void *, s32, u32);
s32 func_003244CC();
void func_00329F18();
void func_00344534();
s32 func_00350D00();
void func_00580D84();
void func_00592A14();
extern M2C_UNK D_00697170;
extern s32 D_00697174;
extern M2C_UNK D_006B2750;
extern M2C_UNK D_006B3C88;

void func_00591B60(void *arg0, s32 arg1) {
    u8 sp[0x40] __attribute__((aligned(16)));
    M2C_UNK ***temp_s2;
    M2C_UNK **temp_v0;

    func_003235D4(arg0, arg1, 1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2750;
    func_00580D84(arg0 + 0x30);
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 1;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s128 *, 0x70) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x4C) = &D_00697170;
    M2C_FIELD(arg0, _Bool *, 0x84) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x40) = &D_006B3C88;
    M2C_FIELD(arg0, f32 *, 0x5C) = 0.55f;
    func_00350D00((sp + 0x0), 4, 0);
    M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0x0);
    M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0x10);
    M2C_FIELD(arg0, s32 *, 0x30) = func_003244CC(arg0, (sp + 0x20));
    func_00344534(arg1, 1);
    temp_s2 = M2C_FIELD(arg0, M2C_UNK ****, 0xC);
    temp_v0 = _Znwj(0xD0);
    func_00592A14(temp_v0, arg1);
    *temp_s2 = temp_v0;
    func_00329F18(arg0);
    D_00697174 = 0;
}
