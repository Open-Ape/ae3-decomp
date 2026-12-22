#include "common.h"

extern s32 D_006354CC;
extern u8 D_006354D0;
extern s32 D_00693CC0;
extern s32 D_00693CC4;
extern s32 D_00693CC8;

s32 func_002CF2B8(void) {
    if (D_006354D0 != 0) {
        return D_00693CC4;
    }
    if (D_006354CC == 2) {
        return D_00693CC0;
    }
    return D_00693CC8;
}
