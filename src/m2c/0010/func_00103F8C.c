#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);
M2C_UNK func_002801EC();
s32 func_00281870();
s32 func_0028197C();
M2C_UNK Octaword_fromText();
extern M2C_UNK D_006B8140;

void func_00103F8C(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_00281870();
    Octaword_fromText(sp, &D_006B8140);
    func_002801EC(func_0028197C(temp_s0, sp), arg1);
}
