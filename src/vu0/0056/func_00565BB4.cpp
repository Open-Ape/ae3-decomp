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
extern State D_00706820, D_007068D0;
extern s32 D_006499C0;
extern Game D_00649910;
void func_00165578(Effect *, const Text *, v4sf);
int func_00276B68(Body *, Name, int, int, f32);
void func_002767F4(Body *);
f32 func_002773D4(Body *, int, int);
Matrix func_00277E6C(Body *, const Name &);
f32 func_00310D28();
void func_0031040C(Actor *, Name);
int func_00316174(void *, int);
int func_00565BB4(Action *, int);
}

static inline s32 Stage() { return D_006499C0; }
static inline bool IsEarly() { return Stage() == 0 || Stage() == 1; }

static inline f32 Tempo()
{
    f32 tempo[4] = { 118.0f, 118.0f, 130.0f, 122.0f };
    return tempo[D_00649910.stage];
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
    f32 time = now * length + offset[D_00649910.stage];
    time = time / (240.0f / tempo[D_00649910.stage]);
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
    func_00165578(&effect, &copy, position);
}

int func_00565BB4(Action *p, int arg)
{
    Actor *actor = p->actor;
    Body *body = actor->body;
    f32 now = func_00310D28();
    if (p->timer < 0.0f) {
        f32 *length = &p->length;
        p->timer = 0.0f;
        p->start = now;
        if (func_00276B68(body, IsEarly() ? Name(D_00706890) : Name(D_007068B0), 0, 0, 0.0f))
            func_002767F4(body);
        *length = func_002773D4(body, 0, 0);
    } else {
        p->timer += p->step;
    }
    if (now < 0.0f) {
        p->timer = -1.0f;
        if (p->elapsed < 5.0f)
            SetState(p, D_007068D0);
        else
            SetState(p, D_00706820);
        return func_00316174(p, arg);
    }
    if (Wrap(p->timer, 120.0f / Tempo()) < p->step) {
        Matrix m = func_00277E6C(body, Name(D_007068F0));
        Spawn(D_00706910, Origin(m));
        func_0031040C(actor, D_00706930);
    }
    p->elapsed = now - p->start;
    body->phase = Phase(now, p->length);
    return 0;
}
