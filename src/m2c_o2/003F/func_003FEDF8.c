#include "common.h"

s32 *func_00400920(s32);
s32 func_00400900(s32);

void func_003FEDF8(s32 arg0, s32 arg1) {
    s32 *p = func_00400920(arg0);
    if (func_00400900(arg0) != 0) {
        if (arg1 != 0) {
            arg1 = 240 / (60 - (arg1 * 58) / 127);
        }
        p[0x80 / 4] = arg1;
        p[0x88 / 4] = 0;
        if (arg1 != 0 && p[0x84 / 4] != 0) {
            p[0] |= 0x400;
        } else {
            p[0] &= ~0x400;
        }
    }
}
