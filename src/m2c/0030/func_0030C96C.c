#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);        /* extern */
s128 *func_0041B800();                       /* extern */
void func_005592AC(void *, s32, s32);

s128 *func_0030C96C(s32 arg0, s32 arg1) {
    s128 *p = func_0041B800(0xA0);
    func_005592AC(p, arg0, arg1);
    return p;
}
