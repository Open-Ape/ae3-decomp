#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);        /* extern */
s128 *func_0041B800();                       /* extern */
void func_005580A4(void *, s32, void *, s32);

s128 *func_0030C6D4(s32 arg0, void *arg1) {
    s128 *p = func_0041B800(0x80);
    func_005580A4(p, arg0, arg1, 1);
    return p;
}
