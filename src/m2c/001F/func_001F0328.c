#include "common.h"

extern u8 D_00699D38[];
u32 func_0038AA78(void *, s32);

s32 func_001F0328(void) {
    switch (func_0038AA78(D_00699D38, 0)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 7;
    case 6:
        return 8;
    default:
        return 0;
    }
}
