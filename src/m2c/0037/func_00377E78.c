#include "common.h"

typedef struct Obj {
    u8 on;
    u8 ready;
    u8 alt;
    u8 swap;
    u8 pad4[0xC];
    u8 a[0x30];
    u8 b[0x30];
} Obj;

extern void func_00234FEC(s32, void *, void *);

void func_00377E78(Obj *o)
{
    if (!o->ready || !o->on)
        return;
    if (o->swap)
        func_00234FEC(2, o->a, o->b);
    else
        func_00234FEC(o->alt ? 1 : 2, o->a, o->b);
}
