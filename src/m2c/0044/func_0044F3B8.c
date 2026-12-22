#include "common.h"

extern s32 D_00630284;

void func_0044F3B8(void) {
    s32 temp_t6;

    temp_t6 = D_00630284 - 1;
    D_00630284 = (temp_t6 < 0) ? 0 : temp_t6;
}
