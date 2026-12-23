#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();
s32 func_001651E4(s32);
M2C_UNK func_00165220(s32);
extern void (*D_006A3568)(void);

void boss_Dinamite_onKill(s32 arg0) {
    s32 temp_s0;

    func_00103DD8(arg0);
    temp_s0 = arg0 + 0x214;
    if (func_001651E4(temp_s0) != 0) {
        func_00165220(temp_s0);
    }
}
