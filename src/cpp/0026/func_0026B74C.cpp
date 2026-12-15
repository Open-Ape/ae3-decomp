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

struct Node;

extern "C" {
const Name *func_00269844(Node *) throw();
Node *func_002697F4(Node *) throw();
}

struct Obj {
    u8 pad[0x10C];
    Node *first;
};

extern "C" Node *func_0026B74C(Obj *self, const Name *key)
{
    Node *n = self->first;
    while (n != 0) {
        if (*func_00269844(n) == *key)
            return n;
        n = func_002697F4(n);
    }
    return 0;
}
