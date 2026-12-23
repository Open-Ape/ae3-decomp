#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004036E0(s32);
s32 DIntr();
M2C_UNK EIntr();

void func_003F7F08(s32 arg0) {
    s32 temp_s1;

    temp_s1 = DIntr();
    func_004036E0(arg0);
    if (temp_s1 != 0) {
        EIntr();
    }
}
