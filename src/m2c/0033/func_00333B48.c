#include "common.h"

void *func_0041B800();                       /* extern */
void func_00596DE4(void *, s32);                 /* extern */

void *func_00333B48(s32 arg0) {
    void *p;

    p = func_0041B800(0x110);
    func_00596DE4(p, arg0);
    return p;
}
