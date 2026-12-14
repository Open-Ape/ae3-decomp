#include "common.h"

typedef void (*Handler)(void *, void *, void *);
extern Handler D_00720248[];

void func_003ABA20(void *self, u8 *items, s32 i)
{
    Handler h = D_00720248[i];
    void *p = items + i * 16;
    h(self, self, p);
}

