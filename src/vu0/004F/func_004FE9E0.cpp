#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: ppacw asm builds the vector constant in GPRs as retail does */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Entry {
    u8 pad[0x10];
    Entry() {}
};

/* placement form without throw(): no null test on the result */
inline void *operator new(unsigned int, void *p) { return p; }

struct Obj {
    f32 f0;
    u8 pad4[4];
    u8 b8;
    u8 b9;
    u8 padA[0x16];
    u128 v20;
    u128 v30;
    Entry entries[3];
    Obj(f32 f, s32 a, s32 b)
        : f0(f), b8(a), b9(b), v20(MakeVec4(0.0f, 0.0f, 0.0f, 1.0f)), v30(MakeVec4(1.0f, 0.0f, 0.0f, 1.0f))
    {
    }
};

extern "C" void func_004FE9E0(void *p, f32 f, s32 a, s32 b)
{
    new (p) Obj(f, a, b);
}
