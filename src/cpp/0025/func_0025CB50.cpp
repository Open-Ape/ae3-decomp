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
int func_0025C9E0(void *, int);
int func_0025C358();
int func_0050D7B8(Entry *, int, int);
}
struct B_0025CB50 {
    Pair *entries;
    int count;
    B_0025CB50(void *key);
};

B_0025CB50::B_0025CB50(void *key)
{
    if (!D_0072D450) {
        func_0036D498(D_0072D458);
        D_0072D450 = 1;
        atexit(func_0025D474);
    }
    List *list = (List *)func_0036D6F4(D_0072D458, key);
    if (list) {
        count = func_0025C9E0(key, 0);
        entries = new Pair[count];
        int filter = func_0025C358();
        Pair *p = entries;
        Entry *e = list->ptr;
        for (int i = 0; i < list->count; i++, e++) {
            if (func_0050D7B8(e, filter, 0)) {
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
