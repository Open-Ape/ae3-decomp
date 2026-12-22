#include "common.h"

extern s32 D_006354CC;
extern u8 D_006354D0;
extern s32 D_006923B0;
extern s32 D_006923B8;
extern s32 D_006923C0;
extern s32 D_006923C8;

s32 func_0029BC38(void) {
    if (D_006354D0 != 0) {
        return D_006923C0;
    }
    if (D_006354CC == 0) {
        return D_006923B0;
    }
    if (D_006354CC == 2) {
        return D_006923B8;
    }
    if (D_006354CC == 0xE) {
        return D_006923C8;
    }
    return 0;
}
