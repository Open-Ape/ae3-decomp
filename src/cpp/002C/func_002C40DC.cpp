#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline bool Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    u64 n = ~lo;
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

struct Name {
    v4si v[2];
    bool operator==(const Name &o) const { return Eq128((u128)v[0], (u128)o.v[0]) && Eq128((u128)v[1], (u128)o.v[1]); }
};

struct Entry {
    Name name;
    u8 pad[0x30];
};

extern "C" {
extern Entry D_00740AD0[9];

Entry *func_002C40DC(const Name *n)
{
    Entry *e = D_00740AD0;
    for (s32 i = 0; i < 9; i++, e++) {
        if (e->name == *n) {
            return e;
        }
    }
    return 0;
}
}
