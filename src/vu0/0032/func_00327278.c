/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 for the retail instruction sequence. */
#include "common.h"

typedef s128 Name[2];
typedef float Vec __attribute__((vector_size(16)));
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

static inline Vec Scale(Vec a, f32 b)
{
    return __builtin_mips5900_vmulf(15, a, b, a);
}

typedef struct {
    u128 point;
    u8 pad[24];
    s32 index;
    u8 hit;
} Trace;

void func_0029023C(Trace *, u128, u128, s32, s32, s32);
f32 func_0036F548(void *, f32, f32);
void Octaword_fromText(Name *, const char *);
void *func_00165494(void *, s128 *, s128, s128, s128);
extern u8 D_00698E48[];
extern const char D_0070A580[];

void func_00327278(u128 a, u128 b, u128 axis, f32 amount)
{
    Trace trace;
    u16 handle[8];
    Name key;
    func_0029023C(&trace, a, b, 0, 0, 0);
    if (trace.hit) {
        amount *= func_0036F548(D_00698E48, 0.8f, 1.0f);
        Octaword_fromText(&key, D_0070A580);
        Vec scale = Scale((Vec)Pack(1, 1, 1, 0), amount);
        func_00165494(handle, key, (s128)trace.point, (s128)scale, (s128)axis);
    }
}
