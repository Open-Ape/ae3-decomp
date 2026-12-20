#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Names inferred from the animation calls, position updates and map test. */
struct Name { u128 lo, hi; };

struct Settings {
    u8 pad[0x20];
    Name name;
    u8 pad40[0x50];
    f32 speed;
};
struct Model { u8 pad[0x40]; u128 pos; Vec dir; };
struct Owner {
    u8 pad[0x14];
    Model *model;
    u8 pad18[8];
    void **target;
};
struct State { s32 first, second; };
struct Action {
    void *vt;
    Owner *owner;
    State state;
    u8 pad10[8];
    Settings *settings;
    f32 begin, end;
    u8 pad24[0x1C];
    f32 elapsed, duration;
    u128 start, target;
    void *hit;
};
struct Result { Vec point; void *object; };

static inline f32 getY(Vec v)
{
    f32 y;
    /* matching device: extract the rotated Y lane as a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

extern "C" {
extern f32 D_00635488;
s32 func_00276B68(Model *, Name *, s32, s32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
s128 func_004C1B3C(void *, s128, s128, void **);
u128 func_0047DACC(u128, f32);
Words func_00312E68(Result *, Words);
void func_00276234(void *, s128 *);

extern const Name D_00704C30;
extern const State D_00704C50;
extern const f32 D_00704C60;
u8 func_00275ED4(void *, s32);
s128 func_003167D4(void **);
void func_00276538(s32, s128);
void *func_0030FFD0(Owner *, void *);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
f32 func_0036DA14(f32);
s32 func_00316174(void **, s32);

s32 func_00559938(Action *p, s32 arg)
{
    Owner *owner = p->owner;
    Model *model = owner->model;
    Name name;
    Result result;
    State copy, next;
    s128 point;
    if (p->elapsed < 0.0f) {
        if (!func_00275ED4(model, 0))
            return 2;
        p->start = model->pos;
        Vec target = (Vec)func_003167D4(owner->target);
        Vec dir = __builtin_mips5900_vsub(15, target, (Vec)p->start, target);
        func_00276538((s32)model, (s128)dir);
        if (func_00276B68(model, &p->settings->name, 0, 0, 0.0f))
            func_002767F4(model);
        p->duration = func_002773D4(model, 0, 0);
        Owner *current = p->owner;
        p->elapsed = 0.0f;
        void *map = func_0030FFD0(current, 0);
        if (map) {
            f32 distance = p->settings->speed * p->end;
            Vec offset = __builtin_mips5900_vmulf(15, model->dir, distance, model->dir);
            Vec start = (Vec)p->start;
            Vec end = __builtin_mips5900_vadd(15, start, offset, start);
            p->target = (u128)end;
            p->target = (u128)func_004C1B3C(map, (s128)start, (s128)end, &p->hit);
        } else {
            p->target = p->start;
            p->hit = 0;
        }
        name = D_00704C30;
        func_0036252C(&name, (s128)p->start, 64, 64, 0, 0, 0, 1.0f);
    }
    p->elapsed += D_00635488;
    if (p->elapsed < p->begin)
        return 0;
    if (p->elapsed < p->end) {
        Vec start = (Vec)p->start;
        u128 target = p->target;
        f32 t = func_0036DA14((p->elapsed - p->begin) / (p->end - p->begin) * 1.5707964f);
        Vec v = blend(start, (Vec)target, t);
        u128 adjusted = func_0047DACC((u128)v, getY((Vec)model->pos));
        point = (s128)func_00312E68(&result, (Words)adjusted);
        func_00276234(model, &point);
        return 0;
    }
    /* matching device: keep the reset load after the two local state copies. */
    register const f32 *reset asm("t5") = &D_00704C60;
    next = D_00704C50;
    copy = next;
    p->state.first = next.first;
    /* matching device: the load depends on completion of the local copy. */
    asm("" : "+r"(reset) : "m"(copy));
    p->elapsed = *reset;
    p->state.second = next.second;
    return func_00316174(&p->vt, arg);
}
}
