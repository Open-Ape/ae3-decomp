#include "common.h"

/* Provisional layout of the action and its actor. */
typedef float Vec __attribute__((vector_size(16)));
struct Name { u128 lo, hi; };
struct Body { u8 pad[0x40]; Vec pos; };
struct Model { u8 pad[0x1A0]; Name name; };
struct Actor {
    u8 pad[0x10];
    Model *model;
    Body *body;
    u8 pad18[8];
    void *control;
    void *sound;
    u8 pad28[0x18];
    s32 kind;
};
struct Action {
    void *vt;
    Actor *actor;
    f32 time;
    f32 duration;
};

extern f32 game_pictureTime;
extern "C" {
extern const Name D_00705510, D_00705530;
void monkeyBody_setMood(Actor *, s32);
void senses_reset(void *, s32);
Vec senses_getTarget(void *);
void Puppet_setDirection(Body *, Vec);
s32 Puppet_setMotion(Body *, Name *, s32, s32, f32);
void Puppet_applyMotions(Body *);
f32 Puppet_getMotionLength(Body *, s32, s32);
void Puppet_setRate(Body *, s32, f32);
void monkeyBody_showExclamation(Actor *);
void effects_playAt(void *, Name *, u128);
s32 sound_playAt(Name *, u128, s32, s32, u8, s32, u8, f32);
void monkeyEvents_restart(void *);
s32 monkey_NoticeProcess_update(Action *self, s32 flags);
}

static inline bool bit(s32 flags, s32 index)
{
    return (flags >> index) & 1;
}

/* Startles the monkey: turns it to what it noticed, shows an exclamation mark and plays the motion at 1.5 times the
 * speed to its end. */
s32 monkey_NoticeProcess_update(Action *self, s32 flags)
{
    Actor *actor = self->actor;
    Body *body = actor->body;
    void *control = actor->control;

    if (bit(flags, 0) || (u8)(flags >> 1 & 1))
        return 1;
    if (self->time < 0.0f) {
        monkeyBody_setMood(actor, 2);
        senses_reset(control, 1);
        Vec goal = senses_getTarget(control);
        Puppet_setDirection(body, __builtin_mips5900_vsub(15, goal, body->pos, goal));
        if (Puppet_setMotion(body, &actor->model->name, 0, 0, 0.0f))
            Puppet_applyMotions(body);
        self->duration = Puppet_getMotionLength(body, 0, 0) * 0.6666666f;
        Puppet_setRate(body, 0, 1.5f);
        self->time = 0.0f;
        monkeyBody_showExclamation(actor);
#ifndef VERSION_SCPS_15096
        if (actor->kind == 1) {
            s32 handle[4];
            Name copy, key;
            u128 lo = D_00705510.lo;
            u128 hi = D_00705510.hi;
            key.lo = lo;
            key.hi = hi;
            /* matching device: finish the first name before its copy. */
            __asm__("" : "+r"(lo) : "m"(key));
            copy.lo = lo;
            u128 position = (u128)body->pos;
            /* matching device: load the position between the two halves of the copy. */
            __asm__("" : "+r"(hi) : "r"(position));
            copy.hi = hi;
            effects_playAt(handle, &copy, position);
            u128 center = (u128)body->pos;
            key = D_00705530;
            sound_playAt(&key, center, 64, 64, 0, 0, 0, 1.0f);
        }
#endif
    }
    self->time += game_pictureTime;
    if (self->time < self->duration)
        return 0;
    monkeyEvents_restart(actor->sound);
    return 2;
}
