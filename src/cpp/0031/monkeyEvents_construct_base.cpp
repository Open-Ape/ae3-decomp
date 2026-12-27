#include "common.h"
#include "name_compare.h"
typedef int v4si __attribute__((vector_size(16)));

struct Key {
    v4si q0;
    v4si q1;
    bool IsZero() { return emptyName((u128)q0) && emptyName((u128)q1); }
};

struct Entry {
    s32 v[7];
    Entry() {}
};

struct Source {
    Key pad000[3];
    Key k060;
    Key pad080;
    Key k0A0;
    Key k0C0;
    Key k0E0;
    Key k100;
    Key pad120[3];
    Key k180;
    Key k1A0;
    Key k1C0;
    Key pad1E0[10];
    Key k320;
};

struct List {
    Entry *entries;
    s32 count;
};

static inline bool IsZero(const v4si &a, const v4si &b) { return emptyName((u128)a) && emptyName((u128)b); }
extern "C" void *monkeyEvent_find(const Key *);
extern "C" Entry monkeyEvent_construct(void *, s32, s32);

extern "C" void monkeyEvents_construct_base(List *list, Source *src)
{
    Entry tmp[9];
    s32 i;

    list->count = 0;
    if (!IsZero(src->k100.q0, src->k100.q1)) tmp[list->count++] = monkeyEvent_construct(monkeyEvent_find(&src->k100), 4, 0);
    if (!IsZero(src->k1C0.q0, src->k1C0.q1)) tmp[list->count++] = monkeyEvent_construct(monkeyEvent_find(&src->k1C0), 2, 0);
    if (!IsZero(src->k060.q0, src->k060.q1)) tmp[list->count++] = monkeyEvent_construct(monkeyEvent_find(&src->k060), 3, 0);
    if (!IsZero(src->k180.q0, src->k180.q1)) tmp[list->count++] = monkeyEvent_construct(monkeyEvent_find(&src->k180), 1, 0);
    if (!IsZero(src->k1A0.q0, src->k1A0.q1)) tmp[list->count++] = monkeyEvent_construct(monkeyEvent_find(&src->k1A0), 1, 0);
    if (!IsZero(src->k320.q0, src->k320.q1)) tmp[list->count++] = monkeyEvent_construct(monkeyEvent_find(&src->k320), 0, 1);
    if (!IsZero(src->k0A0.q0, src->k0A0.q1)) tmp[list->count++] = monkeyEvent_construct(monkeyEvent_find(&src->k0A0), 0, 0);
    if (!IsZero(src->k0C0.q0, src->k0C0.q1)) tmp[list->count++] = monkeyEvent_construct(monkeyEvent_find(&src->k0C0), 0, 0);
    if (!IsZero(src->k0E0.q0, src->k0E0.q1)) tmp[list->count++] = monkeyEvent_construct(monkeyEvent_find(&src->k0E0), 0, 0);
    Entry *entries = new Entry[list->count];
    list->entries = entries;
    s32 n = list->count;
    for (i = 0; i < n; i++) entries[i] = tmp[i];
}
