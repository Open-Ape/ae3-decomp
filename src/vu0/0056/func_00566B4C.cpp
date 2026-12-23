#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Step { int first, second; };
struct Name {
    s128 v[2];
    Name() {}
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
    Name &operator=(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; return *this; }
};
/* matching device: the name passed to 00165578 has its own type, so its two stores do not
   order against the position load, while the stores of the first copy do. */
struct Text { u64 w[4]; } __attribute__((aligned(16)));
struct Effect { s32 id; } __attribute__((aligned(16)));
struct Hit { u128 point; void *object; u8 pad14[0x2C]; };
struct Body { u8 pad0[0x40]; u128 position; v4sf direction; };
struct Actor {
    u8 pad0[0x14];
    Body *body;
    u8 pad18[8];
    void *mover;
    u8 pad24[0x1C];
    s32 surface;
};
struct Task {
    struct Table { void *first; void (*destroy)(Task *); } *table;
};
struct Action {
    void *table;
    Actor *actor;
    u8 kind;
    Step next;
    Task *task;
};

extern "C" {
extern const Name D_00706B20, D_00706B40;
extern const Step D_00706B60;
extern const char D_00706B68[], D_00706B78[], D_00706B80[];
void func_00165578(Effect *, const Text *, u128);
Task *func_0030C280(Actor *, u128, s32);
void func_003103A8(Actor *, s32);
u128 func_00313194(Hit *, u128);
s32 func_00316174(void *, s32);
s32 func_003161B8(Task **, s32, u8, u8);
s32 func_003167B0(void *);
s32 func_00316814(void *);
void func_00316848(void *, v4sf);
s32 func_00317764(u128);
f32 func_00317798(u128);
s32 func_00317A3C(const Name &);
void func_00317EB4(u128);
void Octaword_fromText(Name *, const char *);
s32 func_0036252C(const Name &, u128, s32, s32, s32, s32, s32, f32);
s32 func_00566B4C(Action *, s32);
}

static inline u128 SetY(u128 p, f32 y)
{
    u128 lo;
    /* matching device: replace Y and retain the X lane of p. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    v2di hi = __builtin_mips5900_pcpyud((v2di)p, (v2di)p);
    return (u128)__builtin_mips5900_pcpyld(hi, (v2di)lo);
}

static inline v4sf Scale(v4sf v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline void SetTask(Action *self, Task *task)
{
    Task *old = self->task;
    if (old)
        old->table->destroy(old);
    self->task = task;
}

s32 func_00566B4C(Action *self, s32 arg)
{
    Actor *actor = self->actor;
    Body *body = actor->body;
    void *mover = actor->mover;

    Hit hit;
    Name name;

    if (!self->task) {
        const char *motion;
        func_003103A8(actor, 2);
        func_00317EB4(body->position);
        u128 point = func_00313194(&hit, body->position);
        if (self->kind) {
            motion = D_00706B68;
        } else if (func_00317764(point)) {
            point = SetY(point, func_00317798(point));
            actor->surface = 1;
            motion = D_00706B80;
        } else {
            motion = D_00706B78;
            if (!func_003167B0(mover) && !func_00316814(mover))
                func_00316848(mover, Sub((v4sf)body->position, Scale(body->direction, 50.0f)));
        }
        Octaword_fromText(&name, motion);
        SetTask(self, func_0030C280(actor, point, func_00317A3C(name)));
    }
    if (func_003161B8(&self->task, arg, 0, 0)) {
        if (actor->surface == 1) {
            Effect effect;
            Text copy;
            copy = *(const Text *)&D_00706B20;
            name = D_00706B20;
            func_00165578(&effect, &copy, body->position);
            u128 position = body->position;
            name = D_00706B40;
            func_0036252C(name, position, 64, 64, 0, 0, 0, 1.0f);
        }
        if (self->kind) {
            Step copy, next;
            next = D_00706B60;
            self->next.first = next.first;
            copy.first = next.first;
            self->next.second = next.second;
            copy.second = next.second;
            return func_00316174(self, arg);
        }
        return 2;
    }
    return 0;
}
