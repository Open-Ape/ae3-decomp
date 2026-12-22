#include "common.h"

extern s32 D_00635470;
extern s32 D_00649714;
extern u8 D_0069981C;

u8 func_003703D4(void) {
    if ((D_00635470 == 0) && (D_00649714 & 1)) {
        func_003703C4();
    }
    return D_0069981C;
}
