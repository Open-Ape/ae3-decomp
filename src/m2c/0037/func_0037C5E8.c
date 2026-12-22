#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();                    /* extern */
void func_005E6B48(void *, s32);              /* extern */

void *func_0037C5E8(s32 arg0) {
    void *p = func_0041B800(0x1F0);
    func_005E6B48(p, arg0);
    return p;
}
