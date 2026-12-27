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
int stage_countMonkeys(void *, int);
int monkeyMap_isAfterFirstRound();
int MonkeyMapEntry_isPresent(Entry *, int, int);
}
struct StageMonkeyList {
    Pair *entries;
    int count;
    StageMonkeyList(void *key);
};

StageMonkeyList::StageMonkeyList(void *key)
{
    if (!D_0072D450) {
        NameMap_construct(D_0072D458);
        D_0072D450 = 1;
        atexit(monkeyMap_destroyMap);
    }
    List *list = (List *)NameMap_find(D_0072D458, key);
    if (list) {
        count = stage_countMonkeys(key, 0);
        entries = new Pair[count];
        int filter = monkeyMap_isAfterFirstRound();
        Pair *p = entries;
        Entry *e = list->ptr;
        for (int i = 0; i < list->count; i++, e++) {
            if (MonkeyMapEntry_isPresent(e, filter, 0)) {
                int a = e->value.a, b = e->value.b;
                p->a = a;
                p->b = b;
                ++p;
            }
        }
    } else {
        count = 0;
        entries = 0;
    }
}
