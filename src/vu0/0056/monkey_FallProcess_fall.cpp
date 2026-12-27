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
extern const Step monkey_FallProcess_Step_SeeStars;
extern const char D_00706B68[], D_00706B78[], D_00706B80[];
void effects_playAt(Effect *, const Text *, u128);
Task *monkeyProcess_createJump(Actor *, u128, s32);
void monkeyBody_setMood(Actor *, s32);
u128 MonkeyGround_findFarBelow(Hit *, u128);
s32 monkeyProcess_update(void *, s32);
s32 monkeyTask_update(Task **, s32, u8, u8);
s32 senses_getAlarm(void *);
s32 senses_isSuspicious(void *);
void senses_suspect(void *, v4sf);
s32 monkey_isWater(u128);
f32 monkey_getWaterHeight(u128);
s32 monkeyJump_find(const Name &);
void monkey_playHurtSounds(u128);
void Octaword_fromText(Name *, const char *);
s32 sound_playAt(const Name &, u128, s32, s32, s32, s32, s32, f32);
s32 monkey_FallProcess_fall(Action *, s32);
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

s32 monkey_FallProcess_fall(Action *self, s32 arg)
{
    Actor *actor = self->actor;
    Body *body = actor->body;
    void *mover = actor->mover;

    Hit hit;
    Name name;

    if (!self->task) {
        const char *motion;
        monkeyBody_setMood(actor, 2);
        monkey_playHurtSounds(body->position);
        u128 point = MonkeyGround_findFarBelow(&hit, body->position);
        if (self->kind) {
            motion = D_00706B68;
        } else if (monkey_isWater(point)) {
            point = SetY(point, monkey_getWaterHeight(point));
            actor->surface = 1;
            motion = D_00706B80;
        } else {
            motion = D_00706B78;
            if (!senses_getAlarm(mover) && !senses_isSuspicious(mover))
                senses_suspect(mover, Sub((v4sf)body->position, Scale(body->direction, 50.0f)));
        }
        Octaword_fromText(&name, motion);
        SetTask(self, monkeyProcess_createJump(actor, point, monkeyJump_find(name)));
    }
    if (monkeyTask_update(&self->task, arg, 0, 0)) {
        if (actor->surface == 1) {
            Effect effect;
            Text copy;
            copy = *(const Text *)&D_00706B20;
            name = D_00706B20;
            effects_playAt(&effect, &copy, body->position);
            u128 position = body->position;
            name = D_00706B40;
            sound_playAt(name, position, 64, 64, 0, 0, 0, 1.0f);
        }
        if (self->kind) {
            Step copy, next;
            next = monkey_FallProcess_Step_SeeStars;
            self->next.first = next.first;
            copy.first = next.first;
            self->next.second = next.second;
            copy.second = next.second;
            return monkeyProcess_update(self, arg);
        }
        return 2;
    }
    return 0;
}
