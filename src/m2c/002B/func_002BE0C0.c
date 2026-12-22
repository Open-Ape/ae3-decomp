#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();             /* extern */
void func_0054434C(void *, s32, s32, s32);   /* extern */

M2C_UNK **func_002BE0C0(s32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK **p;

    p = func_0041B800(0x1C0);
    func_0054434C(p, arg0, arg1, arg2);
    return p;
}
