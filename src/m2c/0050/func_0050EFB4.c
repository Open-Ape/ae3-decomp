#include "common.h"

void *func_0025F0CC(void *);
int func_0025F230(void *, s32);
void func_003AB450(void *, s32, s32, f32, f32);

void func_0050EFB4(void *p, s32 a, s32 b, s32 c, f32 x, f32 y)
{
    void *v = func_0025F0CC(p);
    /* matching device: preserve the neighboring load and store order. */
    __asm__ volatile("" ::: "memory");

    v = (void *)func_0025F230(v, a);
    func_003AB450(v, b, c, x, y);
}
