// EntityTable_find: find the entry in a 256-slot pointer table with state < 2 whose two 128-bit keys equal key[0..1].
#include "common.h"
#include "name_compare.h"
#include "game/objects/EntityTable.h"
struct Key { u128 a; u128 b; };
struct Entry {
    u8 pad0[0x10];
    Key key;
    u8 pad30[0x1C];
    u32 state;
    bool Match(const Key *k) { return sameName(key.a, k->a) && sameName(key.b, k->b); }
};
static inline bool IsValid(Entry *e) { return e && e->state < 2; }
extern "C" Entry *EntityTable_find(EntityTable *self, const Key *k)
{
    for (Entry **p = (Entry **)self->entries; p != (Entry **)self->entries + 256; ++p) {
        if (IsValid(*p) && (*p)->Match(k)) return *p;
    }
    return 0;
}
