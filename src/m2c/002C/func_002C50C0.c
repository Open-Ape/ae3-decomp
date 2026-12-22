#include "common.h"

extern s32 D_006354CC;
extern u8 D_006354D0;
extern s32 D_00693A60;
extern s32 D_00693A64;
extern s32 D_00693A68;

s32 func_002C50C0(void) {
    if (D_006354D0 != 0) {
        return D_00693A64;
    }
    if (D_006354CC == 2) {
        return D_00693A60;
    }
    return D_00693A68;
}
