#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector interpolation. */
typedef float Vec __attribute__((vector_size(16)));
struct State { s32 low, high; };
struct Model {
    u8 pad[0x40];
    Vec pos;
    u8 pad50[0xCD];
    u8 flag;
};
struct Owner { u8 pad[0x14]; Model *model; };

extern "C" {
extern f32 game_pictureTime;
f32 Vector_dot(Vec, Vec);
void Puppet_setPosition(Model *, Vec *);
s32 monkeyProcess_update(void *, s32);
}

static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

/* Field offsets inferred from the two position vectors and elapsed time update. */
struct Action {
    void *vt;
    Owner *owner;
    State state;
    u8 pad10[0x50];
    f32 speed;
    Vec start, end;
    u8 pad90[0xE0];
    s32 count;
    s32 pad174;
    u8 timer[0xEC];
    f32 duration, elapsed;
};
extern "C" {
extern State D_007066E0, monkey_HoverProcess_Step_SlowDown;
void Puppet_setDirection(Model *, Vec);
s32 MonkeyMotion_isAtAnyTrigger(void *);
void monkey_HoverProcess_moveEffects(Action *);

/* Step of the attack in flight in which the monkey speeds up evenly until it is halfway to the first point of its path. */
s32 monkey_HoverProcess_speedUp(Action *p, s32 arg)
{
    f32 step = game_pictureTime;
    Model *model = p->owner->model;
    if (p->elapsed == 0.0f) {
        p->start = model->pos;
        Puppet_setDirection(model, __builtin_mips5900_vsub(15, p->end, p->start, p->end));
        Vec diff = __builtin_mips5900_vsub(15, p->start, p->end, p->start);
        p->duration = __builtin_sqrtf(Vector_dot(diff, diff)) / p->speed;
    } else if (MonkeyMotion_isAtAnyTrigger(p->timer)) {
        model->flag = 1;
    }
    f32 elapsed = p->elapsed, duration = p->duration;
    f32 time = elapsed + step;
    if (time < duration) {
        p->elapsed = time;
        f32 t = time / duration;
        /* matching device: load the start vector before setting up the model argument. */
        asm("" : "+r"(model) : "j"(p->start));
        Vec point = blend(p->start, p->end, t * t * 0.5f);
        Puppet_setPosition(model, &point);
        monkey_HoverProcess_moveEffects(p);
        return 0;
    }
    p->elapsed = elapsed - duration;
    State next, copy;
    if (p->count >= 3) {
        next = D_007066E0;
        copy.low = p->state.low = next.low;
        copy.high = p->state.high = next.high;
    } else {
        copy = monkey_HoverProcess_Step_SlowDown;
        next.low = p->state.low = copy.low;
        next.high = p->state.high = copy.high;
    }
    return monkeyProcess_update(p, arg);
}
}
