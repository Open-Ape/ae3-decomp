#include "common.h"

void *func_0041B800(s32);                 /* extern */
void func_005C8F54(void *, s32);                 /* extern */

void *func_00372210(s32 arg0) {
    void *p = func_0041B800(0xA00);
    func_005C8F54(p, arg0);
    return p;
}
