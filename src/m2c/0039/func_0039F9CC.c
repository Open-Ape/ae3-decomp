#include "common.h"

void func_0039BEEC(void *, s32);                    /* extern */
void *func_0041B800(s32);                         /* extern */

void *func_0039F9CC(s32 arg0) {
    void *p;

    p = func_0041B800(0xD80);
    func_0039BEEC(p, arg0);
    return p;
}
