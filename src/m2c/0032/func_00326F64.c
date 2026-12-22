#include "common.h"

void *func_0041B800(s32);                       /* extern */
void func_005838FC(void *, s32, u8);            /* extern */

void *func_00326F64(s32 arg0, u8 arg1) {
    void *p;

    p = func_0041B800(0x90);
    func_005838FC(p, arg0, arg1);
    return p;
}
