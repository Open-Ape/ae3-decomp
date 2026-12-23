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
    /* matching device: nor/sltiu all-ones test */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

extern "C" {
extern Name D_006E9350;
void *func_002716BC(void) throw();
Name func_003714A0(void *x, const Name &n) throw();
Name Octaword_fromText(const char *) throw();
}

extern "C" bool func_002374E8(const char *s)
{
    Name r = func_003714A0(func_002716BC(), Name(D_006E9350));
    return r == Octaword_fromText(s);
}
