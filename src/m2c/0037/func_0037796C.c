#include "common.h"

void *func_0041B800(s32);           /* extern */
void func_005DD1E4(void *, s32);                 /* extern */

void *func_0037796C(s32 arg0) {
    void *p = func_0041B800(0x320);
    func_005DD1E4(p, arg0);
    return p;
}
