#include "common.h"
s32 func_00162124(s32);
s32 func_0016CD04(s32 a0) {
    s32 r;
    if (func_00162124(a0) & 0x8000) {
        r = 0x8000;
    } else {
        r = 0;
    }
    return r;
}
