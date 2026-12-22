#include "common.h"

void *func_0041B800();                       /* extern */
void func_00598CDC(void *, s32);                 /* extern */

void *func_003345B4(s32 arg0) {
    void *p;

    p = func_0041B800(0xD0);
    func_00598CDC(p, arg0);
    return p;
}
