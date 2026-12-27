#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Layout shared with the take-off action at monkey_JumpProcess_takeOff; names are inferred. */
struct Action;
struct Handler { s32 first, second; };
struct Name { s128 lo, hi; };
/* matching device: the name passed to effects_playAt has its own type, so it keeps its own stack slot. */
struct Text { s64 w[4]; } __attribute__((aligned(16)));
struct Effect { s32 words[4]; };
struct Model {
    u8 pad0[0x40];
    s128 position;
    u8 pad50[0xCD];
    bool airborne;
};
struct Actor {
    u8 pad0[0x14];
    Model *model;
    u8 pad18[0x28];
    s32 side;
};
struct Action {
    void *vtable;
    Actor *actor;
    Handler handler;
    s32 kind;
    u8 pad14[0xC];
    Vec start, end;
    u8 pad40[0x10];
    bool last;
    f32 elapsed, delay, duration;
    u8 pad60[4];
    f32 rise, fall, flight, gravity;
    bool started;
};

extern "C" {
extern const Name D_00704A90, D_00704AB0;
extern const Handler monkey_JumpProcess_Step_Land;
extern f32 game_pictureTime;
void Puppet_setPosition(Model *, const Vec *);
void effects_playAt(Effect *, const Text *, s128);
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32);
void monkey_playJumpSound(s128, s32);
s32 monkeyProcess_update(Action *, s32);
}

static inline f32 getY(Vec v)
{
    f32 y;
    /* matching device: extract the rotated Y lane as a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline Vec setY(Vec v, f32 y)
{
    Words low;
    /* matching device: pair Y with the original X without widening the scalar. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(high, (Pair)low);
}

static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline void spawn(const Name &source, const s128 &position)
{
    Effect effect;
    Text copy;
    Name name;
    name = source;
    copy = *(const Text *)&source;
    effects_playAt(&effect, &copy, position);
}

static inline void playSound(const Name &source, s128 position)
{
    Name name = source;
    sound_playAt(&name, position, 64, 64, 0, 0, 0, 1.0f);
}

static inline void setHandler(Action *self, const Handler &source)
{
    /* The stack copies are kept by the EE compiler. */
    Handler copy, next;
    s32 a = source.first, b = source.second;
    copy.first = a;
    copy.second = b;
    self->handler.first = a;
    self->handler.second = b;
    next.first = a;
    next.second = b;
}

/* matching device: the reference keeps the point's address in its own register before the call. */
static inline void moveTo(Model *model, const Vec &point) { Puppet_setPosition(model, &point); }

/* Second step of a jump: moves the monkey along its arc to the target, where it lands on the ground or begins to swim. */
extern "C" s32 monkey_JumpProcess_fly(Action *self, s32 arg)
{
    Actor *actor = self->actor;
    Model *model = actor->model;
    self->elapsed += game_pictureTime;
    if (self->elapsed < self->delay + self->duration) {
        Vec start = self->start;
        f32 t = self->elapsed - self->delay;
        Vec v = blend(start, self->end, t / self->duration);
        f32 y = self->gravity * (self->flight - t) * t * 0.5f + getY(start);
        moveTo(model, setY(v, y));
        if (self->elapsed < self->rise)
            return 0;
        if (self->elapsed < self->delay + self->duration - self->fall + self->rise)
            model->airborne = true;
        else
            model->airborne = false;
        return 0;
    }
    if (self->kind == 2)
        actor->side = 1;
    else if (self->kind == 1)
        actor->side = 0;
    moveTo(model, self->end);
    if (self->kind == 2) {
        spawn(D_00704A90, (s128 &)self->end);
        playSound(D_00704AB0, (s128)self->end);
    } else {
        monkey_playJumpSound(model->position, 1);
        self->started = false;
    }
    if (self->last)
        return 2;
    setHandler(self, monkey_JumpProcess_Step_Land);
    return monkeyProcess_update(self, arg);
}
