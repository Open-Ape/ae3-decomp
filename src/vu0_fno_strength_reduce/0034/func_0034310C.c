/* matching device: folder options -Os -G0 -mvu0-use-vf1-vf31 -fno-strength-reduce preserve instruction order. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)low);
}

typedef int Lanes __attribute__((vector_size(16)));

static inline Lanes Pair(f32 x, f32 y)
{
    Lanes p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Lanes zw = Pair(z, w);
    Lanes xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

extern void *D_00697CF8;
void func_0035043C(u8 *);
void func_0031C440(void *);
void func_00350538(u8 *);
void func_003506F8(void *, s128);
void func_00323CAC(void **);
void func_00345838(u8 *);
void func_0033C474(void **);

void func_0034310C(u8 *self)
{
    u32 i;
    u8 *p;

    func_0035043C(self);
    if (FIELD(s32, self, 2000) <= 0)
        func_0031C440(D_00697CF8);
    func_00350538(self);
    if (FIELD(s32, self, 2000) <= 0) {
        Vec pos = (Vec)SetY(FIELD(u128, self, 32), FIELD(f32, self, 92));
        Vec offset = (Vec)Pack(0, 1, 0, 0);
        Vec value = __builtin_mips5900_vadd(15, pos, offset, pos);
        func_003506F8(self + 768, (s128)value);
        void **item = FIELD(void **, self, 4);
        if (item)
            func_00323CAC(item);
        func_00345838(self);
    }
    p = self;
    for (i = 0; i < 2; i++) {
        void **item = FIELD(void **, p + (i << 2), 1028);
        if (item)
            func_0033C474(item);
    }
}
