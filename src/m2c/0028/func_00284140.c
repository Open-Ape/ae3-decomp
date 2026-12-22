#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK *D_00649DC0;
extern s32 D_00649DC4;

void func_00284140(s64 arg0, s64 arg1) {
    arg0 += 0x7000;
    arg1 += 0x8000;
    M2C_FIELD(D_00649DC0, s64 *, 0x58) = arg0 | ((arg1 - (((u64) D_00649DC4 >> 1) * 0x10)) << 0x20);
}
