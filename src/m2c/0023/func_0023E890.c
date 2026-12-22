#include "common.h"

s32 func_0015C128(s32);                             /* extern */
s32 func_0015C1E8();                                /* extern */
extern s8 D_00635548;

s32 func_0023E890(void) {
    D_00635548 = 0;
    return func_0015C128(func_0015C1E8()) != 0;
}
