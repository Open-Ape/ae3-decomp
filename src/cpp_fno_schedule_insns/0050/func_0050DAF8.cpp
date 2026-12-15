/* matching device: -fno-schedule-insns preserves the order around the array copy */
#include "common.h"
extern "C" int strcmp(const char *, const char *);

struct Entry { u128 a, b, c; };
struct Array { Entry *data; s32 count; };
struct State {
    u8 pad[16];
    u8 name[64];
    Entry *start, *end, *limit;
};

extern "C" {
extern char D_006EBC90[];
extern s8 D_0072D450;
extern void *D_0072D458;
void func_0036D498(void **);
void func_0025D474();
int atexit(void (*)());
void func_0050E070(Array *, Entry *, s32);
void func_0036D610(void **, void *, Array *);
Entry *func_0050DF74(Entry *, Entry *, Entry *, s32);
void func_0050DF40(Entry *, Entry *, s32);
}

extern "C" void func_0050DAF8(State *s, const char *tag)
{
    if (strcmp(tag, D_006EBC90) == 0 && s->end - s->start != 0) {
        if (!D_0072D450) {
            func_0036D498(&D_0072D458);
            D_0072D450 = 1;
            atexit(func_0025D474);
        }
        void *name = s->name;
        Entry *src = s->start;
        s32 count = s->end - src;
        Array *arr = new Array;
        func_0050E070(arr, src, count);
        func_0036D610(&D_0072D458, name, arr);
        Entry *last = s->end;
        Entry *first = s->start;
        Entry *tail = func_0050DF74(last, last, first, 0);
        func_0050DF40(tail, s->end, 0);
        s->end = (Entry *)((u8 *)s->end - (((u8 *)last - (u8 *)first) >> 4) * 16);
    }
}
