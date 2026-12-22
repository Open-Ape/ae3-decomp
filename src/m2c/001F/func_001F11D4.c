#include "common.h"

extern s32 D_0063F9B0;

void func_001F11D4(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        D_0063F9B0 = 0;
    }
}
