/* matching device: keep the index shift with -fno-strength-reduce and the base first with -fforce-addr. */
#include "common.h"

struct List {
    s32 count;
    void *items[1];
};

struct Holder {
    u8 pad[4];
    List list;
};

struct Obj {
    u8 pad[4];
    Holder *holder;
};

extern "C" void func_0037E3F4(Obj *o)
{
    List *l = &o->holder->list;
    s32 i;

    for (i = 0; i < l->count; i++)
        operator delete(l->items[i]);
    l->count = 0;
}
