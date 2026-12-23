#include "common.h"

/* Sg2 sound engine: func_003FEAF0 and the function after it, func_003FEB68
   (same shape: look up the current voice/track block, then set a field and the 0x80 "changed" flag). */

s32 *func_00400920(s32);
s32 func_00400900(s32);

void func_003FEAF0(s32 arg0, s32 arg1) {
    s32 *p = func_00400920(arg0);
    if (func_00400900(arg0) != 0) {
        if (arg1) {
            *p |= 0x4000;
        } else {
            *p &= ~0x4000;
        }
        *p |= 0x80;
    }
}

void func_003FEB68(s32 arg0, s32 arg1) {
    s32 *p = func_00400920(arg0);
    if (func_00400900(arg0) != 0) {
        p[0x78 / 4] = arg1;
        *p |= 0x80;
    }
}
