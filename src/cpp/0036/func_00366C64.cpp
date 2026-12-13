#include "common.h"
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

// Low 64 bits of pceqw/ppach are all ones when both quadwords are equal.
static inline s64 EqD(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    u64 n;
    __asm__("nor %0,$0,%1" : "=r"(n) : "r"(lo));
    s64 r = 0;
    if (n == 0) {
        r = 1;
        lo = 0;
    }
    return r;
}

static inline s32 Eq128L(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    u64 n;
    s32 r;
    __asm__("nor %0,$0,%1" : "=r"(n) : "r"(lo));
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

// Same test with the packed mask and its complement held in t6/t7.
static inline s32 Eq128H(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    register u64 lo __asm__("$14") = w;
    register u64 n __asm__("$15");
    s32 r;
    __asm__("nor %0,$0,%1" : "=r"(n) : "r"(lo));
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return EqD(a, o.a) && Eq128L(b, o.b); }
    bool Same(const Name &o) const { return EqD(a, o.a) && Eq128H(b, o.b); }
};

extern "C" {
extern Name D_00714B60;
extern Name D_00714B80;
extern Name D_00714BA0;
}

// Returns true when n equals any of the three reserved names.
extern "C" bool func_00366C64(Name n)
{
    Name c;
    c = D_00714B60;
    if (n.Same(c)) {
        return true;
    }
    c = D_00714B80;
    if (n == c) {
        return true;
    }
    c = D_00714BA0;
    return EqD(n.a, c.a) && Eq128L(n.b, c.b);
}
