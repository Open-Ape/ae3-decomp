// EntityTable_find: find the entry in a 256-slot pointer table with state < 2 whose two 128-bit keys equal key[0..1].
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));
static inline bool Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}
struct Key { v4si a; v4si b; };
struct Entry {
    u8 pad0[0x10];
    Key key;
    u8 pad30[0x1C];
    u32 state;
    bool Match(const Key *k) { return Eq128(key.a, k->a) && Eq128(key.b, k->b); }
};
static inline bool IsValid(Entry *e) { return e && e->state < 2; }
struct Table {
    u8 pad0[8];
    Entry *entries[256];
};
extern "C" Entry *EntityTable_find(Table *self, const Key *k)
{
    for (Entry **p = self->entries; p != self->entries + 256; ++p) {
        if (IsValid(*p) && (*p)->Match(k)) return *p;
    }
    return 0;
}
