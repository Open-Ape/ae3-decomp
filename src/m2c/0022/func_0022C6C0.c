#include "common.h"

typedef int Words __attribute__((vector_size(16)));

static inline Words Pair(f32 x, f32 y)
{
    Words p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words zw = Pair(z, w);
    Words xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

extern u128 D_0073B670, D_0073B680, D_0073B690, D_0073B6A0;
extern s32 D_0073B658;
extern u8 D_00647C40[];
void func_0038BE04(void *);
void func_0038BE18(void *);

void func_0022C6C0(s32 init, s32 priority)
{
    s32 other = priority ^ 0xFFFF;
    if (!(other | (init ^ 1))) {
        func_0038BE04(D_00647C40);
        D_0073B670 = Pack(-30.984f, 19, 13.653f, 0);
        D_0073B680 = Pack(-40.722f, 19.804f, 15.925f, 0);
        D_0073B690 = Pack(-6.717f, 19.703f, -62.938f, 0);
        D_0073B6A0 = Pack(-7.516f, 18, -52.97f, 0);
        D_0073B658 = 0;
    }
    if (!(other | init))
        func_0038BE18(D_00647C40);
}
