#include "common.h"

s32 func_001C561C();                                /* extern */
s32 func_00246F88(s32, s32);                        /* extern */

void func_00487B4C(s32 *arg0, s32 arg1) {
    *arg0 = func_00246F88(arg1, func_001C561C());
}
