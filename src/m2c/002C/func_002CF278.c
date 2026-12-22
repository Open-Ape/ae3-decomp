#include "common.h"

extern s32 D_006354CC;
extern u8 D_006354D0;
extern s32 D_00693CB0;
extern s32 D_00693CB4;
extern s32 D_00693CB8;

s32 func_002CF278(void) {
    if (D_006354D0 != 0) {
        return D_00693CB4;
    }
    if (D_006354CC == 2) {
        return D_00693CB0;
    }
    return D_00693CB8;
}
