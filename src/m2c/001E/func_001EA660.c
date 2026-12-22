#include "common.h"

s32 func_0015C128(s32);                             /* extern */
s32 func_0015C1E8();                                /* extern */
extern s32 D_0073A0E0;

s32 func_001EA660(void) {
    D_0073A0E0 += 1;
    return func_0015C128(func_0015C1E8()) != 0;
}
