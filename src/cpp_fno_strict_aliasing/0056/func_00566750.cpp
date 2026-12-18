#include "common.h"

/* matching device: -fno-strict-aliasing keeps the model load after the name copy. */

/* The model pointer is at +0x14. The mover at +0x10 receives a 40-byte result. */
struct State { int first, second; };
struct Name {
    s128 v[2];
    /* matching device: copy the two halves into the by-value argument. */
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Mover { int w[10]; };
struct Body;
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Mover mover;
};
extern const Name D_00706AC0;
extern "C" Mover func_003138C4(Body *, Name, f32);
extern "C" int func_00313A88(Mover *);

extern "C" int func_00566750(Action *p)
{
    Mover *m = &p->mover;
    int result;
    if (!m->w[0]) {
        Mover r = func_003138C4(p->actor->body, D_00706AC0, 1.0f);
        *m = r;
        result = 0;
    } else {
        result = func_00313A88(m) ? 2 : 0;
    }
    return result;
}
