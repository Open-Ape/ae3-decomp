#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: inline the packed equality test for both halves of each name. */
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

/* The two packed halves are inferred from the equality and empty-name tests. */
struct Name {
    v4si a, b;
    bool empty() const { return Eq128(a, (v4si)(s128)0) && Eq128(b, (v4si)(s128)0); }
    u8 operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

extern "C" Name func_002BD604();

extern "C" s32 func_002BD928(const Name *self)
{
    u8 result = 0;
    Name current = func_002BD604();

    /* matching device: load the current name before testing whether the input is empty. */
    asm("" : "+r"(result) : "m"(current.a));
    if (*self == current || self->empty()) {
        result = 1;
    }
    return result;
}
