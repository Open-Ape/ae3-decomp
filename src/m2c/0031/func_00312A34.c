#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
void *func_0041B800(s32);                       /* extern */
void func_0056CAC0(void *, s32, s32);            /* extern */

void *func_00312A34(s32 arg0, s32 arg1) {
    void *p = func_0041B800(0x40);
    func_0056CAC0(p, arg0, arg1);
    return p;
}
