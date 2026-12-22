#include "common.h"

void func_003A13B4(void *, s32);                    /* extern */
void *func_0041B800(s32);                         /* extern */

void *func_003A4604(s32 arg0) {
    void *p;

    p = func_0041B800(0xB60);
    func_003A13B4(p, arg0);
    return p;
}
