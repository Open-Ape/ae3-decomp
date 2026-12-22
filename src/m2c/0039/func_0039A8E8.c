#include "common.h"

void func_00395894(void *, s32);                 /* extern */
void *func_0041B800();                       /* extern */

void *func_0039A8E8(s32 arg0) {
    void *p = func_0041B800(0xDA0);
    func_00395894(p, arg0);
    return p;
}
