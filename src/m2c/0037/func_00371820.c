#include "common.h"

void *func_0041B800(s32);                 /* extern */
void func_005BA654(void *, s32);                 /* extern */

void *func_00371820(s32 arg0) {
    void *p = func_0041B800(0x650);
    func_005BA654(p, arg0);
    return p;
}
