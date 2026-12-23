#include "common.h"
#include "m2c_macros.h"

s32 func_00403808(s32);
s32 DIntr();
M2C_UNK EIntr();

void func_00403478(s32 arg0) {
    s32 temp_s0;

    func_004030E8();
    temp_s0 = DIntr();
    func_00403808(arg0);
    if (temp_s0 != 0) {
        EIntr();
    }
}
