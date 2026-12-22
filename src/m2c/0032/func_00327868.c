#include "common.h"

void *func_0041B800(s32);                       /* extern */
void func_00586390(void *, void *, s32, u8);    /* extern */

void *func_00327868(void *arg0, s32 arg1, u8 arg2) {
    void *p;

    p = func_0041B800(0x70);
    func_00586390(p, arg0, arg1, arg2);
    return p;
}
