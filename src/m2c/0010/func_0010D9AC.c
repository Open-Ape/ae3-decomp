#include "common.h"

extern s32 D_00630270;

void func_0010D9AC(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        D_00630270 = 0;
    }
}
