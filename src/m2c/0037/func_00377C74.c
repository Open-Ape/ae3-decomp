#include "common.h"

void *func_0041B800(s32);           /* extern */
void func_005DFD70(void *, s32);                 /* extern */

void *func_00377C74(s32 arg0) {
    void *p = func_0041B800(0x200);
    func_005DFD70(p, arg0);
    return p;
}
