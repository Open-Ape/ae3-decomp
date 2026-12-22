#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800(); /* extern */
void func_005ED9DC(void *, s32);              /* extern */

void *func_0037F8B0(s32 arg0) {
    void *p = func_0041B800(0x200);
    func_005ED9DC(p, arg0);
    return p;
}
