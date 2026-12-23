#include "common.h"

struct Name {
    s128 a, b;
    Name(const Name &o) { a = o.a; b = o.b; }
};
struct Body { u8 pad[0xF0]; bool flag; };
struct Actor { u8 pad[0x5C]; f32 speed; u8 pad60[0x38]; Body *body; };
struct Obj { void *vt; Actor *actor; };

extern "C" Name Octaword_fromText(const char *) throw();
extern "C" int func_00276B68(Body *, Name, int, int, f32);
extern "C" void func_002767F4(Body *);
extern "C" f32 func_002773D4(Body *, int, int);

extern "C" void func_006189EC(Obj *p, const char *name)
{
    f32 zero = 0.0f;
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (func_00276B68(body, Octaword_fromText(name), 0, 0, zero))
        func_002767F4(body);
    func_002773D4(body, 0, 0);
    actor->speed = zero;
    actor->body->flag = false;
}
