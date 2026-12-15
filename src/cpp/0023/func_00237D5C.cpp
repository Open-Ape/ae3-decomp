#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Name {
    u128 a, b;
    Name() { a = 0; b = 0; }
    bool IsNull() const { return Eq128((v4si)a, (v4si)(__int128_t)0) && Eq128((v4si)b, (v4si)(__int128_t)0); }
};

struct Res237 {
    Name name;
    s32 ref;
};

extern "C" void func_00237DF0(Res237 *a, Res237 *b);

extern "C" void func_00237D5C(Res237 *self)
{
    if (self->ref != 0) {
        if (--self->ref == 0) {
            if (self->name.IsNull())
                return;
            func_00237DF0(self, self);
            self->name = Name();
        }
    }
}
