/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the instruction schedule. */
#include "quadword_pair.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* Inferred from the row stride and the parallel handle and offset arrays. */
struct Parent {
    u8 pad[0x14];
    s32 width;
    u8 pad18[8];
    u128 position;
    u8 pad30[0x80];
    s32 *child;
    u128 *offset;
};

struct Pair { s32 a, b; };

extern "C" {
Pair *func_00256F00(Parent *);
s32 func_001E8BE8(const char *, const char *, QuadwordPair);
s32 func_003704E8(s32);
void func_001E7708(void *, u128);
void func_001E744C(void *, s32);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
void func_001E7510(void *, u128);
}

static inline bool nonzero(u128 v)
{
    Words pair;
    /* matching device: form the zero vector from a packed pair of zero words. */
    asm("ppacw %0,%1,%1" : "=r"(pair) : "r"(0.0f));
    Words eq = __builtin_mips5900_pceqw((Words)v, __builtin_mips5900_ppacw(pair, pair));
    Halves h = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)eq);
    s32 different;
    /* matching device: invert the packed mask and test all lanes. */
    asm("nor %0,$0,%1\n\tsltu %0,$0,%0" : "=r"(different) : "r"(h));
    return different;
}

/* matching device: the byte offset keeps the array base first in the sum. */
static inline s32 &slot(s32 *base, u32 byteOffset)
{
    return *(s32 *)((u8 *)base + byteOffset);
}

extern "C" void func_002579F8(Parent *self, s32 x, s32 y, u128 offset, u128 value,
                              const char *name, const char *key, const QuadwordPair &desc)
{
    /* matching device: reserve s2 and keep the name in s3 through the copy. */
    register u32 reserved asm("s2");
    register const char *first asm("s3") = name;
    QuadwordPair copy = desc;
    u32 index = x + y * self->width;
    /* matching device: the unused output reserves s2 without consuming its value. */
    asm volatile("" : "=r"(reserved), "+r"(first));
    /* The getter returns self + 0x0C. Its two words are copied even when unused. */
    Pair pair = *func_00256F00(self);
    (void)pair;
    if (first && key) {
        s32 *slots = self->child;
        s32 child = func_001E8BE8(first, key, copy);
        u32 byteOffset = index << 2;
        slot(slots, byteOffset) = child;
        if (nonzero(value))
            func_001E7708((void *)func_003704E8(slot(self->child, byteOffset)), value);
        func_001E744C((void *)func_003704E8(slot(self->child, byteOffset)), 1);
        func_001E7484((void *)func_003704E8(slot(self->child, byteOffset)), 1);
        func_001E7490((void *)func_003704E8(slot(self->child, byteOffset)), 0);
        Vec base = (Vec)self->position;
        Vec pos = __builtin_mips5900_vadd(15, base, (Vec)offset, base);
        func_001E7510((void *)func_003704E8(slot(self->child, byteOffset)), (u128)pos);
    }
    self->offset[index] = offset;
}
