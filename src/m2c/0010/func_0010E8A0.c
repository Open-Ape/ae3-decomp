#include "common.h"

typedef struct Entry {
    void *value;
    const char *name;
    s32 pad[2];
} Entry;

typedef struct S {
    u8 pad0[0x1D4];
    Entry *entries;
    s32 count;
    s32 cur;
} S;

void *func_0025F0CC(void);
const char *func_0025F250(void *a, void *key);
s32 strcmp(const char *a, const char *b);

void *func_0010E8A0(S *s, void *key) {
    const char *name = func_0025F250(func_0025F0CC(), key);
    s32 i;
    if (strcmp(s->entries[s->cur].name, name) == 0) {
        return s->entries[s->cur].value;
    }
    for (i = 0; i < s->count; i++) {
        if (strcmp(s->entries[i].name, name) == 0) {
            return s->entries[i].value;
        }
    }
    return (void *)name;
}
