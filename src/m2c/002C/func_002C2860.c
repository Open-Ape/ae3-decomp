#include "common.h"

typedef struct { s32 id; u8 pad[12]; } Entry;
void func_0038DA38(void *, int, u32);
void func_0038F028(s32, s32, f32);

void func_002C2860(void *group, Entry *entries, s32 n)
{
    s32 i;
    for (i = 0; i < (n / 2); ++i) {
        Entry *entry = &entries[i];
        func_0038DA38(group, entry->id, 8);
        func_0038F028((s32)group, entry->id, 0.0f);
    }
    u8 odd = n & 1;
    if (odd) {
        Entry *entry = (Entry *)((i * 16) + (u32)entries);
        func_0038DA38(group, entry->id, 8);
        func_0038F028((s32)group, entry->id, 1.0f);
    }
    func_0038DA38(group, entries[5].id, 8);
}
