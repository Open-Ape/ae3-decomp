#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline v8hi compareWords(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)t);
    return p;
}

static inline s32 equalHalf(u128 a, u128 b)
{
    v8hi p = compareWords(a, b);
    u128 bits = (u128)p;
    s32 r;
    u64 n = ~(u64)bits;
    /* matching device: test all packed comparisons without branching. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

static inline s32 compareAndCopyLow(u128 a, u128 b, u128 &copy)
{
    v8hi p = compareWords(a, b);
    u128 bits = (u128)p;
    /* matching device: reduce the second low half in t6. */
    register s32 r asm("t6");
    u64 n = ~(u64)bits;
    /* matching device: keep the low half live through the pack before saving it. */
    asm("" : "+r"(b) : "r"(p));
    copy = b;
    /* matching device: test all packed comparisons without branching. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

/* Each lookup key spans two consecutive quadwords. */
struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return equalHalf(a, o.a) && equalHalf(b, o.b); }
};

static inline bool compareSecond(const Name &key, Name &copy, const Name &in)
{
    /* matching device: hold the second key in t5 during the low comparison. */
    register u128 low asm("t5") = in.a;
    u128 high = in.b;
    s32 eq = compareAndCopyLow(key.a, low, copy.a);
    /* matching device: defer the copy until the first comparison. */
    asm("" : "+r"(high) : "r"(eq));
    copy.b = high;
    return eq && equalHalf(key.b, high);
}

extern "C" {
extern Name D_006E6CC0, D_006E6CE0;
}

/* Tells whether a real-time demo needs the small models of both heroes; true for the two demos of the travel station. */
extern "C" bool strDemo_showsBothHeroes(const Name *name)
{
    Name first, second;
    return *name == (first = D_006E6CC0) || compareSecond(*name, second, D_006E6CE0);
}
