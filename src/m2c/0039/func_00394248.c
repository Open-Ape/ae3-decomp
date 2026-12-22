#include "common.h"

void func_00391B2C(void *, s32);                 /* extern */
void *func_0041B800();                       /* extern */

void *func_00394248(s32 arg0) {
    void *p = func_0041B800(0xBC0);
    func_00391B2C(p, arg0);
    return p;
}
