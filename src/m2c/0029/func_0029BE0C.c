#include "common.h"

s128 *func_0041B800(s32);
void func_0052DBA0(s128 *, s32, s8 *, s8 *);
extern s8 D_0073FDFC;
extern s8 D_0073FDFD;

static inline s128 *mk_0029BE0C(s32 n, s8 *a, s8 *b) {
    s128 *p = func_0041B800(0x560);
    func_0052DBA0(p, n, a, b);
    return p;
}
s128 *func_0029BE0C(void) {
    s128 *p;

    D_0073FDFC = 0;
    D_0073FDFD = 0;
    p = func_0041B800(0x560);
    func_0052DBA0(p, 0, &D_0073FDFC, &D_0073FDFD);
    return p;
}
