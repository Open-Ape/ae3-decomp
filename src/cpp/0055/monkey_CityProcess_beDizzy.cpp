#include "common.h"

struct State { int first, second; };
struct Name {
    s128 a, b;
    Name(const Name &o) { a = o.a; b = o.b; }
};
struct Body { u8 pad[0x40]; u128 pos; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[8];
    State state;
    u8 pad18[0x68];
    f32 timer;
};
extern "C" const State monkey_CityProcess_Step_KnockDown;
extern const Name D_00704ED0;
extern "C" f32 game_pictureTime;
extern "C" int Puppet_setMotion(Body *, Name, int, int, f32);
extern "C" void Puppet_applyMotions(Body *);
extern "C" f32 Puppet_getMotionLength(Body *, int, int);
extern "C" void monkey_playHurtSounds(u128);
extern "C" void monkeyBody_setMood(void *, int);
extern "C" int monkeyProcess_update(void *, int);

/* Step after the hit by a stage object: the city monkey cries out and stands dizzy for two seconds before it is
 * knocked down. */
extern "C" int monkey_CityProcess_beDizzy(Action *p, int arg)
{
    f32 zero = 0.0f;
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (p->timer < zero) {
        if (Puppet_setMotion(body, D_00704ED0, 0, 0, zero))
            Puppet_applyMotions(body);
        Puppet_getMotionLength(body, 0, 0);
        monkey_playHurtSounds(body->pos);
        monkeyBody_setMood(actor, 2);
        p->timer = zero;
    }
    p->timer += game_pictureTime;
    if (p->timer < 2.0f)
        return 0;
    State copy, next;
    next = monkey_CityProcess_Step_KnockDown;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    return monkeyProcess_update(p, arg);
}
