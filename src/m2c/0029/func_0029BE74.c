#include "common.h"

s128 *func_0041B800(s32);
void func_0052DBA0(s128 *, s32, s8 *, s8 *);
extern s8 D_0073FDFE;
extern s8 D_0073FDFF;

s128 *func_0029BE74(void) {
    s128 *p;

    D_0073FDFE = 0;
    D_0073FDFF = 0;
    p = func_0041B800(0x560);
    func_0052DBA0(p, 2, &D_0073FDFE, &D_0073FDFF);
    return p;
}
