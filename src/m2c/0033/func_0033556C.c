#include "common.h"

void *func_0041B800();                       /* extern */
void func_0059A748(void *, s32);                 /* extern */

void *func_0033556C(s32 arg0) {
    void *p;

    p = func_0041B800(0x140);
    func_0059A748(p, arg0);
    return p;
}
