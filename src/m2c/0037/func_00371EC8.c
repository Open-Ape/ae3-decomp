#include "common.h"

void *func_0041B800(s32);                 /* extern */
void func_005C457C(void *, s32);                 /* extern */

void *func_00371EC8(s32 arg0) {
    void *p = func_0041B800(0x480);
    func_005C457C(p, arg0);
    return p;
}
