#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);
M2C_UNK func_002801EC();
s32 func_00281870();
s32 func_0028197C();
M2C_UNK Octaword_fromText();
extern M2C_UNK D_006C0298;

void boss_Missile_006A5180_onKill(void *arg0) {
    u8 sp[0x20];
    s32 temp_s1;
    s32 temp_s1_2;

    func_00103DD8(arg0);
    temp_s1 = func_00281870();
    Octaword_fromText(sp, &D_006C0298);
    func_002801EC(func_0028197C(temp_s1, sp), M2C_FIELD(arg0, s32 *, 0x158));
    temp_s1_2 = func_00281870();
    Octaword_fromText(sp, &D_006C0298);
    func_002801EC(func_0028197C(temp_s1_2, sp), M2C_FIELD(arg0, s32 *, 0x15C));
    M2C_FIELD(arg0, s32 *, 0x158) = 0;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0;
}
