#include "common.h"

struct State {
    int first, second;
    State(const State &o) : first(o.first), second(o.second) {}
    State operator=(const State &o) { first = o.first; second = o.second; return *this; }
};
/* matching device: writing the stack copy through a union orders it after the timer store. */
union Half { char text[16]; s128 q; };
struct Name {
    s128 v[2];
    Name(const Name &o) { ((Half *)&v[0])->q = o.v[0]; ((Half *)&v[1])->q = o.v[1]; }
};
struct Game { u8 pad[0xB0]; s32 stage; };
struct Body;
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    f32 step;
    u8 pad14[0xC];
    f32 timer;
};

extern "C" {
extern Name D_00706800, D_00706850;
extern State monkey_DanceProcess_Step_FinalPose, monkey_DanceProcess_Step_Dance;
extern s32 D_006499C0;
extern Game playerStatus;
int Puppet_setMotion(Body *, Name, int, int, f32);
void Puppet_applyMotions(Body *);
f32 Puppet_getMotionLength(Body *, int, int);
void Puppet_setRate(Body *, int, f32);
f32 monkeyDance_getGenieTime();
void monkeyBody_showEmotion(Actor *, Name);
int monkeyProcess_update(void *, int);
int monkey_DanceProcess_playIntro(Action *, int);
}

static inline s32 Stage() { return D_006499C0; }
static inline bool IsEarly() { return Stage() == 0 || Stage() == 1; }

static inline f32 Tempo()
{
    f32 tempo[4] = { 118.0f, 118.0f, 130.0f, 122.0f };
    return tempo[playerStatus.stage];
}

static inline f32 Limit()
{
    f32 count = Stage() == 0 ? 4.0f : 2.0f;
    f32 tempo = Tempo();
    return count * 60.0f / tempo;
}

static inline f32 Truncate(f32 x)
{
    f32 r;
    /* matching device: truncate inside the FPU without a move to a general register. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 Wrap(f32 x, f32 period) { return x - Truncate(x / period) * period; }

static inline int Go(Action *p, State next, int arg)
{
    p->state = next;
    return monkeyProcess_update(p, arg);
}

/* Second step of the dance: a short opening motion in time with the music, with effects on every second beat. */
int monkey_DanceProcess_playIntro(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (p->timer < 0.0f) {
        Body *body = actor->body;
        p->timer = 0.0f;
        if (Puppet_setMotion(body, D_00706800, 0, 0, 0.0f))
            Puppet_applyMotions(body);
        Puppet_getMotionLength(body, 0, 0);
        if (!IsEarly())
            Puppet_setRate(actor->body, 0, 0.5f);
    } else {
        p->timer += p->step;
    }
    if (monkeyDance_getGenieTime() < 0.0f) {
        p->timer = -1.0f;
        return Go(p, monkey_DanceProcess_Step_FinalPose, arg);
    }
    const f32 &timer = p->timer;
    if (Limit() <= timer) {
        p->timer = -1.0f;
        return Go(p, monkey_DanceProcess_Step_Dance, arg);
    }
    if (Wrap(p->timer, 120.0f / Tempo()) < p->step)
        monkeyBody_showEmotion(actor, D_00706850);
    return 0;
}
