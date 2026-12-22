#include "common.h"

extern s32 D_006354CC;
extern u8 D_006354D0;

void func_00159C04(s32 arg0) {
    D_006354CC = arg0;
#ifndef VERSION_SCPS_15096
    D_006354D0 = (u32) (arg0 - 4) < 0xAU;
#endif
}
