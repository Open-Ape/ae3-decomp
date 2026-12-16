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
    u8 pad[0x20];
    u128 v20, v30, v40;
    Entry entries[2];
    Obj()
        : v20(MakeVec4(0.0f, 20.0f, 50.0f, 1.0f)),
          v30(MakeVec4(0.0f, 10.0f, 0.0f, 1.0f)),
          v40(MakeVec4(0.0f, 0.0f, 0.0f, 1.0f)) {}
};

extern "C" void func_0054240C(void *p)
{
    new (p) Obj;
}
