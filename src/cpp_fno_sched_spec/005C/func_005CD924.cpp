/* matching device: -fno-sched-spec keeps the end pointer reload on the failed lookup path. */
#include "common.h"

struct Name {
    u128 a, b;
};
struct Entry {
    u8 pad0[0x10];
    Name name;
};
struct Obj {
    u8 pad0[0x2D8];
    Entry **begin;
    Entry **end;
    u8 pad2E0[4];
    Entry *found;
    s32 index;
};
extern "C" int func_0037AB94(Name);

extern "C" void func_005CD924(Obj *p)
{
    p->found = 0;
    Entry **first = p->begin;
    for (s32 i = 0; first != p->end;) {
        Entry *e = *first;
        if (e && func_0037AB94(e->name)) {
            p->index = i;
            p->found = e;
            return;
        }

        ++first;
        ++i;
    }
}
