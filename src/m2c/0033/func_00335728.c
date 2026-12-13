#include "common.h"
#include "m2c_macros.h"

extern s32 D_006971F0;
extern s32 D_006971F8;

void func_00335728(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        D_006971F0 = 0;
        D_006971F8 = 0;
    }
}
