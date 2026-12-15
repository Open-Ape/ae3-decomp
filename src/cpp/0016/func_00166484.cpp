#include "common.h"

struct Vec { s32 *begin; s32 *end; };
struct It {
    s32 *p;
    It() : p(0) {}
    It(s32 *q) : p(q) {}
    bool operator!=(const It &o) const { return p != o.p; }
    It &operator++() { ++p; return *this; }
};
struct O { u8 pad[4]; Vec *v; };

extern "C" void func_00166484(O *o)
{
    Vec *v = o->v;
    It it;
    for (it = It(v->begin); it != It(v->end); ++it) {
    }
}
