#include "common.h"

s32 func_00274A88();                              /* extern */

s32 func_00274AA0(s8 *arg0, s8 *arg1) {
    s32 a;
    while (func_00274A88(*arg0) != 0) {
        a = func_00274A88(*arg0++);
        if (a != func_00274A88(*arg1++)) {
            return 0;
        }
    }
    a = func_00274A88(*arg0);
    a ^= func_00274A88(*arg1);
    return a == 0;
}
