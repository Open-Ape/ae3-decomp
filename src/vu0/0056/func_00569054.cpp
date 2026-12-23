#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the two state words, timer copy and angle calculations. */
struct Model { u8 pad[0x40]; Vec pos; };
struct Actor { u8 pad[0x14]; Model *model; u8 pad18[8]; void **target; };
struct Name { s128 v[2]; };
struct Param { u8 pad[0x80]; Name animation; u8 padA0[0x54]; f32 range; };
struct State { s32 first, second; };
/* Only the model is read here. The remaining 36 bytes are copied as a unit. */
struct Timer {
    Model *model;
    union {
        struct { f32 markers[6]; s32 count; f32 speed, inverse; } active;
        u8 bytes[0x24];
    };
};
struct Action {
    void *vt;
    Actor *actor;
    State state;
    u8 pad10[8];
    Param *param;
    u8 pad1C[0x54];
    Timer timer;
    u8 pad98[8];
    f32 start, end, elapsed;
};

extern "C" {
extern const State D_00706F28;
extern f32 D_00635488;
s32 func_00313A88(Timer *);
s32 func_00316174(Action *, s32);
f32 func_00313B20(Timer *);
f32 func_00313B4C(Timer *);
f32 func_0036DBF4(f32);
void func_00276598(Model *, f32);
void func_00569594(Action *);
void func_00569670(Action *);
/* The first argument is the return buffer for the 40-byte timer. */
void func_003138C4(Timer *, Model *, const Name *, f32);
f32 func_00276580(Model *);
s128 func_003167D4(void **);
f32 func_00359E48(Vec);
f32 func_00312588(f32);

s32 func_00569054(Action *p, s32 flags)
{
    Timer *timer = &p->timer;
    Actor *actor = p->actor;
    if (timer->model) {
        if (func_00313A88(timer)) {
            /* Only the model pointer is initialized for an inactive timer. */
            Timer inactive;
            inactive.model = 0;
            *timer = inactive;
            State copy, next;
            next = D_00706F28;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
            return func_00316174(p, flags);
        }

        f32 phase = func_00313B20(timer) / func_00313B4C(timer);
        f32 start = p->start;
        f32 end = p->end;
        f32 t = (1.0f - func_0036DBF4(phase * 3.1415927f)) * 0.5f;
        func_00276598(actor->model, start * (1.0f - t) + end * t);
        func_00569594(p);
    } else {
        Timer t;
        func_003138C4(&t, actor->model, &p->param->animation, 1.0f);
        *timer = t;
        f32 range = p->param->range * 0.0174532905f;
        p->start = func_00276580(actor->model);
        Actor *current = p->actor;
        Model *model = current->model;
        Vec target = (Vec)func_003167D4(current->target);
        Vec delta = __builtin_mips5900_vsub(15, target, model->pos, target);
        f32 angle = func_00359E48(delta);
        f32 turn = func_00312588(angle - func_00276580(model));
        p->end = ((turn >? -range) <? range) + p->start;
    }
    p->elapsed += D_00635488;
    func_00569670(p);
    return 0;
}
}
