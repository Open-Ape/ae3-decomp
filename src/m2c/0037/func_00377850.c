#include "common.h"

void *func_0041B800(s32);           /* extern */
void func_005DCE18(void *, s32);                 /* extern */

void *func_00377850(s32 arg0) {
    void *p = func_0041B800(0x120);
    func_005DCE18(p, arg0);
    return p;
}
