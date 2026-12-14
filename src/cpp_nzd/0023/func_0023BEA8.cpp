#include "common.h"

struct Table {
    u8 pad[0x128];
    s32 capacity;
    u16 *values;
};
extern "C" void *memcpy(void *, const void *, unsigned int);

static inline int alignedCount(int count, int size, int alignment)
{
    int blocks = (count * size + alignment - 1) / alignment;
    return blocks * alignment / size;
}

extern "C" void func_0023BEA8(Table *table, s32 requested)
{
    if (table->capacity < requested) {
        int count = alignedCount(requested, sizeof(u16), 16);
        u16 *values = new u16[count];
        if (table->values) {
            memcpy(values, table->values, table->capacity * sizeof(u16));
            delete[] table->values;
        }
        table->values = values;
        table->capacity = count;
    }
}
