#include "common.h"

typedef struct {
    u8 pad[0x1C];
    u16 *keys;
    void **values;
    u8 pad24[10];
    u16 count;
} Table;
typedef struct { u8 pad[16]; Table *table; } Owner;

void *func_003A74F0(Owner *owner, s32 key)
{
    Table *t = owner->table;
    u32 i;
    u32 count = t->count;
    for (i = 0; i < count; ++i) {
        if (t->keys[i] == key)
            return t->values[i];
    }
    return 0;
}
