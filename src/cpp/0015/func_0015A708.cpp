#include "common.h"

struct Vec { s32 *start, *finish, *end; };
struct O { Vec *v; };

extern "C" void func_0049AF20(Vec *, s32 *, const s32 &);

extern "C" void func_0015A708(O *o, s32 x)
{
    s32 value = x;
    Vec *v = o->v;
    s32 *pos = v->finish;
    if (pos != v->end) {
        if (pos)
            *pos = value;
        v->finish = pos + 1;
    } else {
        func_0049AF20(v, pos, x);
    }
}
