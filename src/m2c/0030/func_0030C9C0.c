#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);        /* extern */
s128 *func_0041B800();                       /* extern */
void func_00559324(void *, s32, s32);

s128 *func_0030C9C0(s32 arg0, s32 arg1) {
    s128 *p = func_0041B800(0x4C);
    func_00559324(p, arg0, arg1);
    return p;
}
