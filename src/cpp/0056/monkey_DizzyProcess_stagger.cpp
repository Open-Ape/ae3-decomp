#include "common.h"

struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Mover { int w[10]; };
struct Body { u8 pad[0x40]; u128 pos; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Mover mover;
};
extern "C" const State monkey_DizzyProcess_Step_SeeStars;
extern const Name D_00706A10;
extern "C" Mover MonkeyMotion_construct(Body *, Name, f32);
extern "C" int MonkeyMotion_isOver(Mover *);
extern "C" void monkey_playHurtSounds(u128);
extern "C" int monkeyProcess_update(void *, int);

extern "C" int monkey_DizzyProcess_stagger(Action *p, int arg)
{
    Mover *m = &p->mover;
    Body *body = p->actor->body;
    if (!m->w[0]) {
        Mover r = MonkeyMotion_construct(body, D_00706A10, 1.0f);
        *m = r;
        monkey_playHurtSounds(body->pos);
    } else if (MonkeyMotion_isOver(m)) {
        m->w[0] = 0;
        State copy, next;
        /* matching device: preserve the neighboring load and store order. */
        while (0) {}
        next = monkey_DizzyProcess_Step_SeeStars;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
