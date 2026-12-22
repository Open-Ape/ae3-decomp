#include "common.h"

void *func_0041B800(s32);             /* extern */
void func_00543A98(void *, s32);             /* extern */

void *func_002BDEBC(s32 arg0) {
    void *p = func_0041B800(0xC80);
    func_00543A98(p, arg0);
    return p;
}
