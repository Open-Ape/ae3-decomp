#include "common.h"

s32 *func_00400920();
s32 func_00400900(s32);

void func_003FEEA8(s32 arg0, s32 arg1) {
    s32 *p;
    s32 v;

    p = func_00400920(arg0);
    if (func_00400900(arg0) != 0) {
        if (arg1 != 0) {
            v = arg1;
            if (p[1] == 1) {
                v = arg1 << 1;
            }
        } else {
            v = 0;
        }
        p[0x84 / 4] = v;
        if (arg1 != 0 && p[0x80 / 4] != 0) {
            p[0] |= 0x400;
        } else {
            p[0] &= ~0x400;
        }
    }
}
