#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

void func_00315BAC(void *);
f32 func_0036F548(void *, f32, f32);
extern s32 D_00698E48;

/* matching device: insert one word while preserving the other three lanes. */
static inline Vec SetY(Words value, f32 y)
{
    Words lo;
    Pair hi;
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(value));
    hi = __builtin_mips5900_pcpyud((Pair)value, (Pair)value);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

void func_0034BD4C(void *self)
{
    if (M2C_FIELD(self, void **, 0x80)) {
        if (M2C_FIELD(self, s32 *, 0x7C) == 3) {
            f32 scale = func_0036F548(&D_00698E48, -30.0f, -40.0f);
            void *body = M2C_FIELD(self, void **, 0x6C);
            Vec dir = M2C_FIELD(body, Vec *, 0xE0);
            Vec pos = SetY(M2C_FIELD(body, Words *, 0x20), M2C_FIELD(body, f32 *, 0x5C));
            Vec delta = __builtin_mips5900_vmulf(15, dir, scale, dir);
            M2C_FIELD(self, Vec *, 0x90) = __builtin_mips5900_vadd(15, pos, delta, delta);
        }
        void *obj = M2C_FIELD(self, void **, 0x80);
        s128 next = M2C_FIELD(self, s128 *, 0x90);
        func_00315BAC(obj);
        M2C_FIELD(obj, s128 *, 0x10) = next;
    }
}
