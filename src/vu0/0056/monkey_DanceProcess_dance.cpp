#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: vf0 is the fixed VU basis vector. */
register v4sf unit asm("vf0");

struct State {
    int first, second;
    State(const State &o) : first(o.first), second(o.second) {}
    State operator=(const State &o) { first = o.first; second = o.second; return *this; }
};
/* matching device: writing the stack copy through a union orders it after the timer store. */
union Half { char text[16]; s128 q; };
struct Name {
    s128 v[2];
    Name() {}
    Name(const Name &o) { ((Half *)&v[0])->q = o.v[0]; ((Half *)&v[1])->q = o.v[1]; }
};
/* matching device: the name passed to 00165578 has its own type, so it keeps its own stack slot. */
struct Text { s128 v[2]; };
struct Matrix { s128 r[4]; Matrix(const Matrix &); };
struct Effect { s32 id; } __attribute__((aligned(16)));
struct Game { u8 pad[0xB0]; s32 stage; };
struct Body { u8 pad[0x100]; f32 phase; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    f32 step, elapsed, start, length;
    f32 timer;
};

extern "C" {
extern Name D_00706890, D_007068B0, D_007068F0, D_00706910, D_00706930;
extern State monkey_DanceProcess_Step_FinalPose, monkey_DanceProcess_Step_ScratchItself;
extern s32 D_006499C0;
extern Game playerStatus;
void effects_playAt(Effect *, const Text *, v4sf);
int Puppet_setMotion(Body *, Name, int, int, f32);
void Puppet_applyMotions(Body *);
f32 Puppet_getMotionLength(Body *, int, int);
Matrix Puppet_markMatrixByName(Body *, const Name &);
f32 monkeyDance_getGenieTime();
void monkeyBody_showEmotion(Actor *, Name);
int monkeyProcess_update(void *, int);
int monkey_DanceProcess_dance(Action *, int);
}

static inline s32 Stage() { return D_006499C0; }
static inline bool IsEarly() { return Stage() == 0 || Stage() == 1; }

static inline f32 Tempo()
{
    f32 tempo[4] = { 118.0f, 118.0f, 130.0f, 122.0f };
    return tempo[playerStatus.stage];
}

static inline f32 Truncate(f32 x)
{
    f32 r;
    /* matching device: truncate inside the FPU without a move to a general register. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 Wrap(f32 x, f32 period) { return x - Truncate(x / period) * period; }

static inline f32 Phase(f32 now, f32 length)
{
    f32 tempo[4] = { 118.0f, 118.0f, 130.0f, 122.0f };
    f32 offset[4] = { 0.0f, 0.3f, 0.3f, 0.25f };
    f32 time = now * length + offset[playerStatus.stage];
    time = time / (240.0f / tempo[playerStatus.stage]);
    return Wrap(time, length);
}

static inline void SetState(Action *p, State next) { p->state = next; }

static inline v4sf Origin(const Matrix &m)
{
    v4sf t;
    t = __builtin_mips5900_vmulbc(15, (v4sf)m.r[0], unit, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.r[1], unit, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.r[2], unit, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (v4sf)m.r[3], unit, 8, t);
}

static inline void Spawn(const Name &source, v4sf position)
{
    Effect effect;
    Name name;
    Text copy;
    name.v[0] = source.v[0];
    name.v[1] = source.v[1];
    copy.v[0] = source.v[0];
    copy.v[1] = source.v[1];
    effects_playAt(&effect, &copy, position);
}

/* Main step: the monkey dances in time with the genie; it scratches itself afterwards if this lasted less than 5
 * seconds, else it strikes a pose. */
int monkey_DanceProcess_dance(Action *p, int arg)
{
    Actor *actor = p->actor;
    Body *body = actor->body;
    f32 now = monkeyDance_getGenieTime();
    if (p->timer < 0.0f) {
        f32 *length = &p->length;
        p->timer = 0.0f;
        p->start = now;
        if (Puppet_setMotion(body, IsEarly() ? Name(D_00706890) : Name(D_007068B0), 0, 0, 0.0f))
            Puppet_applyMotions(body);
        *length = Puppet_getMotionLength(body, 0, 0);
    } else {
        p->timer += p->step;
    }
    if (now < 0.0f) {
        p->timer = -1.0f;
        if (p->elapsed < 5.0f)
            SetState(p, monkey_DanceProcess_Step_ScratchItself);
        else
            SetState(p, monkey_DanceProcess_Step_FinalPose);
        return monkeyProcess_update(p, arg);
    }
    if (Wrap(p->timer, 120.0f / Tempo()) < p->step) {
        Matrix m = Puppet_markMatrixByName(body, Name(D_007068F0));
        Spawn(D_00706910, Origin(m));
        monkeyBody_showEmotion(actor, D_00706930);
    }
    p->elapsed = now - p->start;
    body->phase = Phase(now, p->length);
    return 0;
}
