#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
void *func_0041B800(s32);                       /* extern */
void func_0056C9A4(void *, s32, s32, s32);       /* extern */

void *func_0031296C(s32 arg0, s32 arg1, s32 arg2) {
    void *p = func_0041B800(0x1C);
    func_0056C9A4(p, arg0, arg1, arg2);
    return p;
}
