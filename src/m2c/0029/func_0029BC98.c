#include "common.h"

extern s32 D_006354CC;
extern u8 D_006354D0;
extern s32 D_006923B4;
extern s32 D_006923BC;
extern s32 D_006923C4;
extern s32 D_006923CC;

s32 func_0029BC98(void) {
    if (D_006354D0 != 0) {
        return D_006923C4;
    }
    if (D_006354CC == 0) {
        return D_006923B4;
    }
    if (D_006354CC == 2) {
        return D_006923BC;
    }
    if (D_006354CC == 0xE) {
        return D_006923CC;
    }
    return 0;
}
