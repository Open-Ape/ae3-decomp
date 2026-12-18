/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 -fno-optimize-sibling-calls for the retail instruction sequence. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline s32 Empty(u128 value)
{
    Words eq = __builtin_mips5900_pceqw((Words)value, (Words)(u128)0);
    typedef short Half __attribute__((vector_size(16)));
    Half packed = __builtin_mips5900_ppach((Half)(u128)0, (Half)eq);
    u128 bits = (u128)packed;
    u64 mask = bits;
    s32 result;
    /* matching device: reduce the packed comparison to a flag. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec Scale(Vec a, f32 b)
{
    return __builtin_mips5900_vmulf(15, a, b, a);
}

static inline Vec Normalize(Vec v)
{
    /* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
    register Vec z asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(z, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

int func_003167B0(void *);
u8 func_00316814(void *);
void func_00316848(void *, s128);

void func_00317DFC(u8 *self, const u128 *input)
{
    void *obj = FIELD(void *, self, 0x20);
    if (!func_003167B0(obj) && !func_00316814(obj)) {
        void *body = FIELD(void *, self, 0x14);
        u128 value = *input;
        Vec dir = Empty(value) ? FIELD(Vec, body, 0x50) : Normalize((Vec)value);
        Vec point = Sub(FIELD(Vec, body, 0x40), Scale(dir, 50.0f));
        func_00316848(obj, (s128)point);
    }
}
