#include "common.h"

struct Pair { int a, b; };
struct Entry { u8 pad[32]; Pair value; int tail[2]; };
struct List { Entry *ptr; int count; };

extern "C" {
extern s8 D_0072D450;
extern u8 D_0072D458[];
void func_0036D498(void *);
void func_0025D474();
int atexit(void (*)());
s32 func_0036D6F4(void *, void *);
int func_0025C358();
int func_0050D7B8(Entry *, int, int);
}

extern "C" s32 func_0025C9E0(void *key, u8 skip)
{
    if (!D_0072D450) {
        func_0036D498(D_0072D458);
        D_0072D450 = 1;
        atexit(func_0025D474);
    }

    List *list = (List *)func_0036D6F4(D_0072D458, key);
    if (!list)
        return 0;

    int filter = func_0025C358();
    int count = 0;
    for (int i = 0; i < list->count; ++i) {
        Entry *e = list->ptr + i;
        if (func_0050D7B8(e, filter, skip))
            ++count;
    }
    return count;
}
