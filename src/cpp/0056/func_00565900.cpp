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
extern State D_00706820, D_00706838;
extern s32 D_006499C0;
extern Game D_00649910;
int func_00276B68(Body *, Name, int, int, f32);
void func_002767F4(Body *);
f32 func_002773D4(Body *, int, int);
void func_00277118(Body *, int, f32);
f32 func_00310D28();
void func_0031040C(Actor *, Name);
int func_00316174(void *, int);
int func_00565900(Action *, int);
}

static inline s32 Stage() { return D_006499C0; }
static inline bool IsEarly() { return Stage() == 0 || Stage() == 1; }

static inline f32 Tempo()
{
    f32 tempo[4] = { 118.0f, 118.0f, 130.0f, 122.0f };
    return tempo[D_00649910.stage];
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
    return func_00316174(p, arg);
}

int func_00565900(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (p->timer < 0.0f) {
        Body *body = actor->body;
        p->timer = 0.0f;
        if (func_00276B68(body, D_00706800, 0, 0, 0.0f))
            func_002767F4(body);
        func_002773D4(body, 0, 0);
        if (!IsEarly())
            func_00277118(actor->body, 0, 0.5f);
    } else {
        p->timer += p->step;
    }
    if (func_00310D28() < 0.0f) {
        p->timer = -1.0f;
        return Go(p, D_00706820, arg);
    }
    const f32 &timer = p->timer;
    if (Limit() <= timer) {
        p->timer = -1.0f;
        return Go(p, D_00706838, arg);
    }
    if (Wrap(p->timer, 120.0f / Tempo()) < p->step)
        func_0031040C(actor, D_00706850);
    return 0;
}
