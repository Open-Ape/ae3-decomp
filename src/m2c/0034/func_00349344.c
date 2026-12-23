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
void func_0020C0F8(f32, f32, f32, f32);
void func_00349B50(void *, const char *);
s32 func_00350988(void);
extern const char D_00712088[], D_00712098[];

void func_00349344(void *self, s128 point, s128 axis)
{
    u16 handle[8];
    Name key;
    Octaword_fromText(&key, D_00712078);
    s128 scale = (s128)Pack(1, 1, 1, 0);
    func_00165494(handle, &key, point, scale, axis);
    ((u8 *)func_001652F0(handle))[1] = 1;
    func_0020C0F8(0.15f, 2.0f, 0.2f, 0.0f);
    func_00349B50(self, func_00350988() == 3 ? D_00712088 : D_00712098);
}
