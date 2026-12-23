#include "common.h"

typedef struct { u128 lo, hi; } Name;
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

void Octaword_fromText(Name *, const char *);
void *func_001652F0(u16 *);
/* The fourth argument carries a complete scale vector. The callee ignores it. */
void *func_00165494(void *, Name *, s128, s128, s128);
extern const char D_00712078[];
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
extern Name D_007120C0;

void func_00349430(s128 point, s128 axis)
{
    u16 handle[8];
    Name key;
    Octaword_fromText(&key, D_00712078);
    s128 scale = (s128)Pack(1, 1, 1, 0);
    func_00165494(handle, &key, point, scale, axis);
    ((u8 *)func_001652F0(handle))[1] = 1;
    key = D_007120C0;
    func_0036252C(&key, point, 64, 64, 0, 0, 0, 1.0f);
}
