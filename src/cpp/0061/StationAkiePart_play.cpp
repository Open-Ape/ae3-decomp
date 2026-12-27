#include "common.h"

struct Name {
    s128 a, b;
    Name(const Name &o) { a = o.a; b = o.b; }
};
struct Body { u8 pad[0xF0]; bool flag; };
struct Actor { u8 pad[0x5C]; f32 speed; u8 pad60[0x38]; Body *body; };
struct Obj { void *vt; Actor *actor; };

extern "C" Name Octaword_fromText(const char *) throw();
extern "C" int Puppet_setMotion(Body *, Name, int, int, f32);
extern "C" void Puppet_applyMotions(Body *);
extern "C" f32 Puppet_getMotionLength(Body *, int, int);

extern "C" void StationAkiePart_play(Obj *p, const char *name)
{
    f32 zero = 0.0f;
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (Puppet_setMotion(body, Octaword_fromText(name), 0, 0, zero))
        Puppet_applyMotions(body);
    Puppet_getMotionLength(body, 0, 0);
    actor->speed = zero;
    actor->body->flag = false;
}
