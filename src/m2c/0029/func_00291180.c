#include "common.h"

typedef struct { u128 q[4]; } L;
extern void *D_00691FE0;
extern u8 D_00691FE4;
void *_Znwj(u32);
void func_00523C44(void *, L *, u8 *);

void *func_00291180(void) {
    if (D_00691FE0 == NULL) {
        L l;
        u8 *f = &D_00691FE4;
        l.q[2] = 0;
        l.q[3] = 0;
        l.q[0] = 0;
        l.q[1] = 0;
        *f = 0;
        func_00523C44(_Znwj(0x140), &l, f);
    }
    return D_00691FE0;
}
