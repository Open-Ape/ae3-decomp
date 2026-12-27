#include "common.h"

struct Pair { int a, b; };
struct Entry { u8 pad[32]; Pair value; int tail[2]; };
struct List { Entry *ptr; int count; };

extern "C" {
extern s8 D_0072D450;
extern u8 D_0072D458[];
void NameMap_construct(void *);
void monkeyMap_destroyMap();
int atexit(void (*)());
s32 NameMap_find(void *, void *);
int monkeyMap_isAfterFirstRound();
int MonkeyMapEntry_isPresent(Entry *, int, int);
}

/* How many monkeys there are in a stage in the present state of the game; the second argument leaves out the secret
 * monkeys of the passwords. */
extern "C" s32 stage_countMonkeys(void *key, u8 skip)
{
    if (!D_0072D450) {
        NameMap_construct(D_0072D458);
        D_0072D450 = 1;
        atexit(monkeyMap_destroyMap);
    }

    List *list = (List *)NameMap_find(D_0072D458, key);
    if (!list)
        return 0;

    int filter = monkeyMap_isAfterFirstRound();
    int count = 0;
    for (int i = 0; i < list->count; ++i) {
        Entry *e = list->ptr + i;
        if (MonkeyMapEntry_isPresent(e, filter, skip))
            ++count;
    }
    return count;
}
