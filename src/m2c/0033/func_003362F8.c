#include "common.h"

void *func_0041B800();                       /* extern */
void func_0059BDB0(void *, s32);                 /* extern */

void *func_003362F8(s32 arg0) {
    void *p;

    p = func_0041B800(0x1B0);
    func_0059BDB0(p, arg0);
    return p;
}
