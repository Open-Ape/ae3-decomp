#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3F4();                 /* extern */
s32 func_0020B470();                          /* extern */

void func_0044377C(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    u8 *p;

    p = (u8 *)arg0 + 0x188;
    i = 0xF;
    do {
        if (func_0020B470(p) == 0) {
            func_0020B3F4(p, arg2);
            return;
        }
        i--;
        p += 8;
    } while (i >= 0);
}
