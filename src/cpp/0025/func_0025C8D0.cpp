#include "common.h"

/* Inferred from the name comparison, 48-byte stride and flag lookup. */
struct Name { u128 a, b; };
struct Entry { Name name; s32 index; u8 pad24[12]; };
struct List { Entry *ptr; int count; };

extern "C" {
extern u8 D_00649910[];
extern s8 D_0072D450;
extern u8 D_0072D458[];
void func_0036D498(void *);
void func_0025D474();
int atexit(void (*)());
List *func_0036D6F4(void *, void *);
int func_0025C358();
int func_0050D7B8(Entry *, int, int);
}

extern "C" s32 func_0025C8D0(void *key, u8 skip)
{
    u8 *flags = D_00649910;
    if (!D_0072D450) {
        func_0036D498(D_0072D458);
        D_0072D450 = 1;
        atexit(func_0025D474);
    }

    List *list = func_0036D6F4(D_0072D458, key);
    if (!list)
        return 0;

    /* matching device: keep the count in s1 across the filter call, even for an empty list. */
    register int count asm("s1") = 0;
    int filter = func_0025C358();

    for (int i = 0; i < list->count; ++i) {
        Entry *e = list->ptr + i;
        /* matching device: form the flag address with index before base. */
        if (func_0050D7B8(e, filter, skip) &&
            ((u8 *)((u32)e->index + (u32)flags))[0xcc])
            ++count;
    }
    return count;
}
