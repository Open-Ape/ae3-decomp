#include "common.h"

void *func_0041B800();                       /* extern */
void func_005B1B00(void *, s32, s32);            /* extern */

void *func_003545D8(s32 arg0, s32 arg1) {
    void *p = func_0041B800(0xD0);
    func_005B1B00(p, arg0, arg1);
    return p;
}
