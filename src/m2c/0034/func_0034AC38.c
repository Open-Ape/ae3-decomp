#include "common.h"
#include "m2c_macros.h"

void func_00350FF8(s32);
s32 func_00351064();
void func_003510C4(s32);
s32 func_00351130();

void func_0034AC38(void) {
    s32 temp_v0;

    func_00350FF8(func_00351064() + 1);
    temp_v0 = func_00351130();
    if (temp_v0 > 0) {
        func_003510C4(temp_v0 - 1);
    }
}
