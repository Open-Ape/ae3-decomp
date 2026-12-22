#include "common.h"

extern s32 D_006318A8;

void func_001165B4(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        D_006318A8 = 0;
    }
}
