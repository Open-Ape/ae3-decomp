#include "common.h"

/* Offsets inferred from the animation clock, model flag and state change. */
struct State { s32 lo, hi; };
struct Name { u128 a, b; };
struct Info { f32 duration; u8 pad[0x2C]; };
struct Model { u8 pad[0x11D]; bool flag; };
struct Data { u8 pad[0x348]; f32 delay; };
struct Actor {
    u8 pad[8];
    Data *data;
    u8 pad0C[8];
    Model *model;
    u8 pad18[8];
    s32 h;
};
struct Action {
    void *vt;
    Actor *actor;
    State state;
    bool done;
    f32 elapsed, duration, length;
};

extern "C" {
extern const f32 D_00705594, D_00705598;
extern const State D_00705568;
extern f32 game_pictureTime;
Name monkey_LookAroundProcess_chooseLookMotion(Action *);
s32 Puppet_setMotion(Model *, const Name *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
void MotionTriggers_construct(Info *, const Name *);
s32 senses_isSuspicious(s32);
void senses_giveUpSearch(s32);
s32 monkeyProcess_update(Action *, s32);

/* Plays the look motion with a pause in it, gives up the search halfway, and hesitates again if the monkey has become
 * suspicious once more. */
s32 monkey_LookAroundProcess_look(Action *p, s32 arg)
{
    Actor *actor = p->actor;
    Model *model = actor->model;
    s32 h = actor->h;
    Data *data = actor->data;
    if (p->elapsed < 0.0f) {
        Name name = monkey_LookAroundProcess_chooseLookMotion(p);
        if (Puppet_setMotion(model, &name, 0, 0, 0.0f))
            Puppet_applyMotions(model);
        p->length = Puppet_getMotionLength(model, 0, 0);
        Info info;
        MotionTriggers_construct(&info, &name);
        p->duration = info.duration;
        p->elapsed = 0.0f;
    } else {
        p->elapsed += game_pictureTime;
    }
    if (p->elapsed < p->duration)
        return 0;
    if (p->elapsed < p->duration + data->delay) {
        model->flag = true;
        if ((arg & 1) == 1)
            p->elapsed = p->duration + data->delay;
        return 0;
    }
    /* matching device: form the address of 0.5f in t5 for the midpoint test. */
    register const f32 *half asm("t5") = &D_00705594;
    asm("" : "+r"(half));
    if (p->elapsed < (p->length + p->duration) * *half + data->delay) {
        model->flag = false;
        if (senses_isSuspicious(h))
            senses_giveUpSearch(h);
        return 0;
    }
    if (p->elapsed < p->length + data->delay)
        return 0;
    if ((arg & 1) == 1)
        return 1;
    if (p->done)
        return 2;
    if (senses_isSuspicious(h)) {
        State copy, next;
        /* matching device: reuse t5 for -1.0f and load it after both state copies. */
        register const f32 *reset asm("t5") = &D_00705598;
        next = D_00705568;
        copy = next;
        p->state.lo = next.lo;
        asm("" : "+r"(reset) : "m"(copy));
        p->elapsed = *reset;
        p->state.hi = next.hi;
        return monkeyProcess_update(p, arg);
    }
    return 2;
}
}
