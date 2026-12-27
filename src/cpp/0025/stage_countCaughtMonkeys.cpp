#include "common.h"

/* Inferred from the name comparison, 48-byte stride and flag lookup. */
struct Name { u128 a, b; };
struct Entry { Name name; s32 index; u8 pad24[12]; };
struct List { Entry *ptr; int count; };

extern "C" {
extern u8 playerStatus[];
extern s8 D_0072D450;
extern u8 D_0072D458[];
void NameMap_construct(void *);
void monkeyMap_destroyMap();
int atexit(void (*)());
List *NameMap_find(void *, void *);
int monkeyMap_isAfterFirstRound();
int MonkeyMapEntry_isPresent(Entry *, int, int);
}

/* How many monkeys of a stage are caught; the second argument leaves out the secret monkeys of the passwords. */
extern "C" s32 stage_countCaughtMonkeys(void *key, u8 skip)
{
    u8 *flags = playerStatus;
    if (!D_0072D450) {
        NameMap_construct(D_0072D458);
        D_0072D450 = 1;
        atexit(monkeyMap_destroyMap);
    }

    List *list = NameMap_find(D_0072D458, key);
    if (!list)
        return 0;

    /* matching device: keep the count in s1 across the filter call, even for an empty list. */
    register int count asm("s1") = 0;
    int filter = monkeyMap_isAfterFirstRound();

    for (int i = 0; i < list->count; ++i) {
        Entry *e = list->ptr + i;
        /* matching device: form the flag address with index before base. */
        if (MonkeyMapEntry_isPresent(e, filter, skip) &&
            ((u8 *)((u32)e->index + (u32)flags))[0xcc])
            ++count;
    }
    return count;
}
