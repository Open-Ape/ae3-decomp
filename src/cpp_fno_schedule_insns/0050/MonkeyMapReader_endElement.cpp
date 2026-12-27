/* matching device: -fno-schedule-insns preserves the order around the array copy */
#include "common.h"
#include "game/game/MonkeyMapReader.h"
extern "C" int strcmp(const char *, const char *);

struct Entry { u128 a, b, c; };
struct Array { Entry *data; s32 count; };

extern "C" {
extern char D_006EBC90[];
extern s8 D_0072D450;
extern void *D_0072D458;
void NameMap_construct(void **);
void monkeyMap_destroyMap();
int atexit(void (*)());
void MonkeyMapEntries_construct(Array *, Entry *, s32);
void NameMap_add(void **, void *, Array *);
Entry *vector_copy_MonkeyMapEntry(Entry *, Entry *, Entry *, s32);
void vector_destroyRange_MonkeyMapEntry(Entry *, Entry *, s32);
}

/* At the end of a stage puts its list of monkeys into the map under the name of the stage and empties the list for the
 * next. */
extern "C" void MonkeyMapReader_endElement(MonkeyMapReader *s, const char *tag)
{
    if (strcmp(tag, D_006EBC90) == 0 && (Entry *)s->end - (Entry *)s->begin != 0) {
        if (!D_0072D450) {
            NameMap_construct(&D_0072D458);
            D_0072D450 = 1;
            atexit(monkeyMap_destroyMap);
        }
        void *name = (u8 *)&s->name;
        Entry *src = (Entry *)s->begin;
        s32 count = (Entry *)s->end - src;
        Array *arr = new Array;
        MonkeyMapEntries_construct(arr, src, count);
        NameMap_add(&D_0072D458, name, arr);
        Entry *last = (Entry *)s->end;
        Entry *first = (Entry *)s->begin;
        Entry *tail = vector_copy_MonkeyMapEntry(last, last, first, 0);
        vector_destroyRange_MonkeyMapEntry(tail, (Entry *)s->end, 0);
        s->end = (Entry *)((u8 *)(Entry *)s->end - (((u8 *)last - (u8 *)first) >> 4) * 16);
    }
}
