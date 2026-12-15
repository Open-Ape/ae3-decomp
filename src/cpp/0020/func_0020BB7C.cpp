#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: nor/sltiu tail of the 128-bit compare */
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
};

struct Obj20B {
    u8 pad[0x10];
    Name name;
};

static inline bool Match(const Obj20B *o, const Name *n)
{
    return Eq128(o->name.a, n->a) && Eq128(o->name.b, n->b);
}

struct Iter20B {
    Obj20B **p;
    Iter20B(Obj20B **q) : p(q) {}
    Obj20B *operator*() const { return *p; }
    Iter20B &operator++() { p++; return *this; }
    bool operator!=(const Iter20B &o) const { return p != o.p; }
};

struct Vec20B {
    Obj20B **begin_;
    Obj20B **end_;
    Iter20B begin() { return Iter20B(begin_); }
    Iter20B end() { return Iter20B(end_); }
};

extern "C" {
extern Vec20B D_00647A78;
}

/* Index of the registered object with the given name, or -1. */
extern "C" s32 func_0020BB7C(const Name *name)
{
    s32 i = 0;
    for (Iter20B it = D_00647A78.begin(); it != D_00647A78.end(); ++it, ++i) {
        if (Match(*it, name)) {
            return i;
        }
    }
    return -1;
}
