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
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Entry235 {
    Name name;
    u8 pad[0x50];
};

extern "C" {
extern Entry235 *D_00649094;
extern s32 D_00649098;
}

extern "C" Entry235 *func_00235290(const Name *name)
{
    for (s32 i = 0; i < D_00649098; i++) {
        Entry235 *e = &D_00649094[i];
        if (e->name == *name)
            return e;
    }
    return 0;
}
