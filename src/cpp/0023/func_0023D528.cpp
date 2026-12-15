#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Entry_0023D528 {
    Name name;
    u8 pad20[0x10];
};
struct Table_0023D528 {
    s32 m0;
    s32 count;
    u8 pad8[8];
    Entry_0023D528 *entries;
};

extern "C" s32 func_0023D528(Table_0023D528 *t, const Name *key)
{
    s32 i;
    for (i = 0; i < t->count; i++) {
        if (t->entries[i].name == *key) {
            return i;
        }
    }
    return -1;
}
