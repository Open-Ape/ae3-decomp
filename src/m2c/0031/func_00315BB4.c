#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
void *func_0041B800(s32);                       /* extern */
void func_00571E44(void *, s32, s32);            /* extern */

void *func_00315BB4(s32 arg0, s32 arg1) {
    void *p = func_0041B800(0x70);
    func_00571E44(p, arg0, arg1);
    return p;
}
