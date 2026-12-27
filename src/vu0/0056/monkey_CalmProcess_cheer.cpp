#include "common.h"
#include "game/entity/parts.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the numerator for the inverse length. */
register Vec unit asm("vf0");

/* Layout shared with the other actor actions that hold a sub-task at +0x10; names are inferred. */
struct State { s32 first, second; };
struct Name {
    s128 v[2];
    Name() {}
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Task { virtual ~Task(); };
struct Body {
    u8 pad00[0x40];
    s128 position;
    Vec direction;
    u8 pad60[0xA0];
    f32 time;
};
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Task *task;
    u8 pad14[4];
    s32 *target;
    s32 index;
};
struct Texts { const char *text[4]; };
struct Random;

extern const Name D_00705600, D_00705620;
extern "C" {
extern Random gameRandom;
extern s32 D_0072D4F0;
extern f32 game_pictureTime;
extern const s128 D_007055F0; /* "player" */
extern const State monkey_CalmProcess_Step_Idle, monkey_CalmProcess_Step_Turn;
extern const Texts D_00705680;
void monkeyBody_setMood(Actor *, s32);
Entity *getPlayer();
/* matching device: the name goes by value, which makes the stack copy seen in retail. */
Task *monkeyProcess_createMotion(Actor *, Name, f32, f32);
/* matching device: the definition narrows the last two arguments to bytes. */
s32 monkeyTask_update(Task **, s32, s32, s32);
s32 monkeyProcess_update(Action *, s32);
void Puppet_setDirection(Body *, s128);
s32 Random_int(Random *, s32, s32);
Name Octaword_fromText(const char *);
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline bool isKind(PlayerPart *playerPart, s32 kind) { return playerPart->action() == kind; }

static inline void setTask(Action *self, Task *next)
{
    delete self->task;
    self->task = next;
}

static inline void changeState(Action *self, const State &source)
{
    /* matching device: the second local copy keeps the stack stores that retail makes. */
    State next, copy;
    next = source;
    self->state.first = next.first;
    copy.first = next.first;
    self->state.second = next.second;
    copy.second = next.second;
}

/* True on the frame in which the animation passes the given time. */
static inline bool passed(Action *self, f32 time)
{
    f32 now = self->actor->body->time;
    return now >= time && now < game_pictureTime + time;
}

static inline void playRandom(Body *body)
{
    s128 position = body->position;
    Texts texts = D_00705680;
    Name name = Octaword_fromText(texts.text[Random_int(&gameRandom, 0, 4)]);
    sound_playAt(&name, position, 64, 64, 0, 0, 0, 1.0f);
}

/* Lets a monkey that sees the hero as Super Monkey turn to him and cheer or dance with random cries, then go on with
 * its path or turn away. */
extern "C" s32 monkey_CalmProcess_cheer(Action *self, s32 arg)
{
    Actor *actor = self->actor;
    Body *body = actor->body;
    if (!self->task) {
        self->index = D_0072D4F0;
        D_0072D4F0 = (D_0072D4F0 + 1) & 3;
        monkeyBody_setMood(actor, 0);
        if (isKind((PlayerPart *)getPlayer()->query(D_007055F0), 4))
            setTask(self, monkeyProcess_createMotion(actor, D_00705600, self->index * 0.12f + 0.6f, 0.0f));
        else
            setTask(self, monkeyProcess_createMotion(actor, D_00705620, self->index * 0.13f + 0.5f, 0.0f));
    } else {
        Vec direction = normalized(sub(getPlayer()->position, (Vec)body->position));
        Vec turned = blend(body->direction, direction, self->index * 0.02f + 0.24f);
        Puppet_setDirection(body, (s128)turned);
        if (passed(self, 0.2f))
            playRandom(self->actor->body);
    }
    if (monkeyTask_update(&self->task, arg, 0, 0)) {
        if (*self->target)
            changeState(self, monkey_CalmProcess_Step_Idle);
        else
            changeState(self, monkey_CalmProcess_Step_Turn);
        return monkeyProcess_update(self, arg);
    }
    return 0;
}
