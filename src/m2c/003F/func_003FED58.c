#include "common.h"

s32 func_00400900();                             /* extern */
s32 *func_00400920();                            /* static */

void func_003FED58(s32 arg0) {
    s32 *temp_s1;

    temp_s1 = func_00400920(arg0);
    if (func_00400900(arg0) != 0) {
        *temp_s1 |= 8;
    }
}
