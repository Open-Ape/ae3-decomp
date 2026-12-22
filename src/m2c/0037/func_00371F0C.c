#include "common.h"

void *func_0041B800(s32);                 /* extern */
void func_005C5EC8(void *, s32);                 /* extern */

void *func_00371F0C(s32 arg0) {
    void *p = func_0041B800(0x430);
    func_005C5EC8(p, arg0);
    return p;
}
