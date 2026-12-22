#include "common.h"

/* Inferred from the 0x90-byte stride and the two byte tests. */
typedef struct {
    u8 pad0[4];
    u8 initialized;
    u8 enabled;
    u8 pad6[0x8A];
} Entry;
typedef struct { Entry *begin, *end; } List;
typedef struct { u8 pad0[0x34]; List *list; } Owner;

extern void *D_0064943C;
s32 func_00254304();
void func_0051CDAC(Entry *);
s32 func_0051CE88(Entry *, u128, s32);

s32 func_00281710(Owner *self, u128 key, s32 arg)
{
    /* matching device: keep the iterator in s1 across initialization of the current entry. */
    register Entry *it asm("s1");
    Entry *e;
    if (func_00254304(D_0064943C, key, arg))
        return 1;
    it = self->list->begin;
    e = it;

    while (e != self->list->end) {
        if (!e->initialized)
            func_0051CDAC(e);
        if (e->enabled && func_0051CE88(it, key, arg))
            return 1;
        it++;
        e = it;
    }
    return 0;
}
