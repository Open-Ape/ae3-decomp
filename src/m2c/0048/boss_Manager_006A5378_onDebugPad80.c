#include "common.h"
#include "m2c_macros.h"

s32 func_002410F8();
M2C_UNK func_002411E4();
M2C_UNK Octaword_fromText();
extern M2C_UNK D_006C2500;

void boss_Manager_006A5378_onDebugPad80(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_002410F8();
    Octaword_fromText(sp, &D_006C2500);
    func_002411E4(temp_s0, sp);
}
