#include "common.h"

/* Object layouts and the two action flag bits are inferred from field accesses. */
struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Body { u8 pad[0x40]; s128 pos; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    f32 time, duration;
};
extern const Name D_00707A90, D_00707AB0;
extern f32 D_00635488;
extern "C" void func_00310614(Actor *);
extern "C" int func_00276B68(Body *, Name, int, int, f32);
extern "C" void func_002767F4(Body *);
extern "C" f32 func_002773D4(Body *, int, int);
extern "C" int func_0036252C(const Name &, s128, int, int, u8, int, u8, f32);

extern "C" int func_0056ECD0(Action *p, int arg)
{
    /* matching device: test the low bit separately from the shifted byte. */
    struct Bits { unsigned first:1; } bits = { (unsigned)arg & 1 };
    if (bits.first || ((arg >> 1) & 1))
        return 1;
    if (p->time < 0.0f) {
        Body *body = p->actor->body;
        func_00310614(p->actor);
        if (func_00276B68(body, D_00707A90, 0, 0, 0.0f))
            func_002767F4(body);
        p->duration = func_002773D4(body, 0, 0);
        p->time = 0.0f;
        /* matching device: keep the time reset ahead of the name copy. */
        __asm__("" : "+r"(p));
        s128 position = body->pos;
        func_0036252C(Name(D_00707AB0), position, 64, 64, 0, 0, 0, 1.0f);
    }
    p->time += D_00635488;
    return p->duration <= p->time ? 2 : 0;
}
