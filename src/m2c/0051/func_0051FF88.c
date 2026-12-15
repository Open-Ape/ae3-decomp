#include "common.h"

typedef struct {
    s32 pad;
    s32 flags;
    u8 rest[0x9C];
} Entry;

typedef struct {
    u8 pad[16];
    s32 count;
    s32 index;
    Entry *entries;
} Table;

Entry *func_0051FF88(Table *table, s32 mask)
{
    _Bool match = 1;
    s32 i, index, count;
    Entry *result;
    if (mask < 0) {
        match = 0;
        mask = ~mask;
    }
    i = 0;
    index = table->index;
    count = table->count;
    result = 0;
    for (; i < count; i++) {
        Entry *entry = &table->entries[index];
        if (((entry->flags & mask) == mask) == match)
            result = entry;
        index++;
        if (index >= count)
            index = 0;
        if (result) {
            table->index = index;
            return result;
        }
    }
    return result;
}
