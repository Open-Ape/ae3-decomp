#include "common.h"

typedef struct {
    u8 pad[20];
    void **entries;
    u8 gap[8];
    int count;
} Table;
int func_0025F6EC(Table **self, int i)
{
    Table *t = *self;
    if (i < 0 || i >= t->count)
        return 0;
    return t->entries[i] != 0;
}
