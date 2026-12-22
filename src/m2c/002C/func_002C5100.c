#include "common.h"

extern s32 D_006354CC;
extern u8 D_006354D0;
extern s32 D_00693A70;
extern s32 D_00693A74;
extern s32 D_00693A78;

s32 func_002C5100(void) {
    if (D_006354D0 != 0) {
        return D_00693A74;
    }
    if (D_006354CC == 2) {
        return D_00693A70;
    }
    return D_00693A78;
}
