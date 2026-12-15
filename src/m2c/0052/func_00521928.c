#include "common.h"

typedef struct {
    const char *name;
    u8 pad4[0xC];
} Entry;

typedef struct {
    Entry *entries;
    s32 count;
} List;

extern char D_006EE7E8[];
int strcmp(const char *, const char *);

void func_00521928(List *l)
{
    s32 i;
    s32 n = l->count;

    for (i = 0; i < n; i++) {
        Entry *e = l->entries + i;
        strcmp(D_006EE7E8, e->name);
    }
}
