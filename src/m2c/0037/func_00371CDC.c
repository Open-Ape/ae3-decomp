#include "common.h"

void *func_0041B800(s32);                 /* extern */
void func_005BD314(void *, s32);                 /* extern */

void *func_00371CDC(s32 arg0) {
    void *p = func_0041B800(0x2D0);
    func_005BD314(p, arg0);
    return p;
}
