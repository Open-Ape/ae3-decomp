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
extern f32 game_pictureTime;
extern "C" void monkeyBody_resetMentality(Actor *);
extern "C" int Puppet_setMotion(Body *, Name, int, int, f32);
extern "C" void Puppet_applyMotions(Body *);
extern "C" f32 Puppet_getMotionLength(Body *, int, int);
extern "C" int sound_playAt(const Name &, s128, int, int, u8, int, u8, f32);

/* Lets the monkey scratch itself with a cry and gives it back its full patience; ends with the motion or when a stop
 * is wanted. */
extern "C" int monkey_ScratchProcess_update(Action *p, int arg)
{
    /* matching device: test the low bit separately from the shifted byte. */
    struct Bits { unsigned first:1; } bits = { (unsigned)arg & 1 };
    if (bits.first || ((arg >> 1) & 1))
        return 1;
    if (p->time < 0.0f) {
        Body *body = p->actor->body;
        monkeyBody_resetMentality(p->actor);
        if (Puppet_setMotion(body, D_00707A90, 0, 0, 0.0f))
            Puppet_applyMotions(body);
        p->duration = Puppet_getMotionLength(body, 0, 0);
        p->time = 0.0f;
        /* matching device: keep the time reset ahead of the name copy. */
        __asm__("" : "+r"(p));
        s128 position = body->pos;
        sound_playAt(Name(D_00707AB0), position, 64, 64, 0, 0, 0, 1.0f);
    }
    p->time += game_pictureTime;
    return p->duration <= p->time ? 2 : 0;
}
