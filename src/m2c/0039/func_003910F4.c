#include "common.h"

s32 func_0038FFB4();                                /* extern */
s32 func_0038FFD4();                                /* extern */
extern s32 D_00699D60;

s32 func_003910F4(void) {
    if (func_0038FFD4() == 0) {
        D_00699D60 += 1;
    }
    return func_0038FFB4() == 1;
}
