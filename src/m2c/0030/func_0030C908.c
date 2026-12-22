#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);        /* extern */
s128 *func_0041B800();                       /* extern */
void func_00558E4C(void *, s32, s32, u8);

s128 *func_0030C908(s32 arg0, s32 arg1, u8 arg2) {
    s128 *p = func_0041B800(0x90);
    func_00558E4C(p, arg0, arg1, arg2);
    return p;
}
