#include "common.h"

typedef struct { u128 row[2]; } Entry;
typedef struct {
    u8 pad[0x10];
    u32 count;
    Entry *items;
    u8 rest[0x20];
    void *allocator;
} Table;

s32 func_003B3CE0(void *, s32);
void func_003BDF08(u128 *, const u128 *);

s32 func_003AF478(Table *t, u32 count, const Entry *src)
{
    t->count = count;
    if (count) {
        Entry *dst = (Entry *)func_003B3CE0(t->allocator, count * 2);
        u32 i;
        for (i = 0; i < count; ++i) {
            func_003BDF08(&dst[i].row[0], &src[i].row[0]);
            dst[i].row[1] = src[i].row[1];
        }
        t->items = dst;
    } else {
        t->items = 0;
    }
    return 0;
}
