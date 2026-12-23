#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();
M2C_UNK func_0016525C();
M2C_UNK func_002801EC();
s32 func_00281870();
s32 func_0028197C();
M2C_UNK Octaword_fromText();
extern M2C_UNK D_006E9C50;

void ShockWaveEntity_onKill(void *arg0) {
    u8 sp[0x20];
    s32 temp_s0;
    void *temp_s2;

    temp_s2 = arg0 + 0x10C;
    if (M2C_FIELD(arg0, s32 *, 0x108) != 0) {
        temp_s0 = func_00281870();
        Octaword_fromText(sp, &D_006E9C50);
        func_002801EC(func_0028197C(temp_s0, sp), M2C_FIELD(arg0, s32 *, 0x108));
    }
    if (func_001651E4(temp_s2) != 0) {
        func_0016525C(temp_s2, 1);
    }
    M2C_FIELD(arg0, s32 *, 0x108) = 0;
}
