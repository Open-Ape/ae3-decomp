#include "common.h"

typedef struct { u8 pad[0x2C]; s32 f2C; } T;
typedef struct { u8 pad[0x68]; T *f68; } I;
void *func_00207F78(void);
I *func_00290F68(void *);
s32 func_00236878(void);
s32 func_00236414(T *, s32);
s32 func_0025C8D0(T *, s32);

/* matching device: pmaxw against zero as asm, low word taken with sll */
static inline s32 MaxZero(s32 a)
{
    u128 r;
    __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(0));
    __asm__("sll %0,%1,0" : "=r"(a) : "r"(r));
    return a;
}

s32 func_00236508(void) {
    T *t = func_00290F68(func_00207F78())->f68;
    s32 n;
    if (!func_00236878()) {
        return func_00236414(t, 0);
    }
    n = func_0025C8D0(t, 0);
    return MaxZero(t->f2C - n);
}
