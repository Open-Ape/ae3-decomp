#include "common.h"

void *func_0041B800(s32);           /* extern */
void func_005DEBC4(void *, s32);                 /* extern */

void *func_00377AB0(s32 arg0) {
    void *p = func_0041B800(0x130);
    func_005DEBC4(p, arg0);
    return p;
}
