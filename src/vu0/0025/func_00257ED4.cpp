/* matching device: -mvu0-use-vf1-vf31 for the position sum. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

struct Pair_001E8BE8 { u128 a, b; };

/* Inferred from the two vector accesses and the child handle at 0x80. */
struct Parent {
    u8 pad[0x20];
    u128 position;
    u8 pad30[0x40];
    u128 offset;
    s32 child;
};

extern "C" {
s32 func_001E8BE8(const char *, const char *, Pair_001E8BE8);
s32 func_003704E8(s32);
void func_001E7708(void *, Words);
void func_001E744C(void *, s32);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
void func_001E7510(void *, u128);
}

static inline bool nonzero(Words v)
{
    Words pair;
    /* matching device: form the zero vector from a packed pair of zero words. */
    asm("ppacw %0,%1,%1" : "=r"(pair) : "r"(0.0f));
    Words eq = __builtin_mips5900_pceqw(v, __builtin_mips5900_ppacw(pair, pair));
    Halves h = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)eq);
    s32 different;
    /* matching device: reserve a0 through the packed mask test. */
    asm("nor %0,$0,%1\n\tsltu %0,$0,%0" : "=r"(different) : "r"(h) : "a0");
    return different;
}

extern "C" void func_00257ED4(Parent *self, u128 offset, Words value,
                              const char *name, const char *key, const Pair_001E8BE8 &pair)
{
    Pair_001E8BE8 copy = pair;
    if (name && key) {
        self->child = func_001E8BE8(name, key, copy);
        bool active = nonzero(value);
        /* matching device: prepare the child handle in a0 in the branch delay slot. */
        register s32 child asm("a0") = self->child;
        asm("" : "+r"(child));
        if (active)
            func_001E7708((void *)func_003704E8(child), value);
        func_001E744C((void *)func_003704E8(self->child), 1);
        func_001E7484((void *)func_003704E8(self->child), 1);
        func_001E7490((void *)func_003704E8(self->child), 0);
        Vec base = (Vec)self->position;
        Vec pos = __builtin_mips5900_vadd(15, base, (Vec)offset, base);
        func_001E7510((void *)func_003704E8(self->child), (u128)pos);
    }
    self->offset = offset;
}
