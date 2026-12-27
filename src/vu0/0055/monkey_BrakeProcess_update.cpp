#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Names inferred from the animation calls, position updates and map test. */
struct Name { u128 lo, hi; };
struct Settings { u8 pad[0x20]; Name name; };
struct Model { u8 pad[0x40]; u128 pos; Vec dir; };
struct Owner {
    u8 pad[0x10];
    Settings *settings;
    Model *model;
    u8 pad18[0x18];
    void *map;
};
struct Action {
    void *vt;
    Owner *owner;
    u8 pad[8];
    Vec start, end;
    f32 elapsed, duration;
};
struct Result { Vec point; void *object; };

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

extern "C" {
extern f32 game_pictureTime;
s32 monkeyBody_runsFast(void *);
s32 Puppet_setMotion(Model *, Name *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
void Puppet_setRate(void *, u32, f32);
s128 navTriangle_followLine(void *, s128, s128, void **);
u128 Vector_withHeight(u128, f32);
Words MonkeyGround_findSmoothly(Result *, Words);
void Puppet_setPosition(void *, s128 *);

/* Lets a fast running monkey slide to a stop, with its brake motion at 1.75 times the speed; ends at once if it does
 * not run fast. */
s32 monkey_BrakeProcess_update(Action *p, s32 flags)
{
    Owner *owner = p->owner;
    Model *model = owner->model;
    if (bool((flags >> 1) & 1))
        return 1;
    if (p->elapsed < 0.0f) {
        if (!monkeyBody_runsFast(owner))
            return 2;
        if (Puppet_setMotion(model, &owner->settings->name, 0, 0, 0.0f))
            Puppet_applyMotions(model);
        p->duration = Puppet_getMotionLength(model, 0, 0) * 0.57142854f;
        Puppet_setRate(model, 0, 1.75f);
        p->elapsed = 0.0f;
        p->start = (Vec)model->pos;
        void *map = owner->map;
        f32 distance = (p->duration * 0.5f) / game_pictureTime;
        Vec offset = __builtin_mips5900_vmulf(15, model->dir, distance, model->dir);
        p->end = __builtin_mips5900_vadd(15, p->start, offset, p->start);
        if (map) {
            p->end = (Vec)navTriangle_followLine(map, (s128)p->start, (s128)p->end, 0);
            p->end = setY(p->end, getY(p->start));
        }
    }
    p->elapsed += game_pictureTime;
    f32 t = p->elapsed / p->duration;
    Vec v = blend(p->start, p->end, t * (2.0f - t));
    Result result;
    s128 point = (s128)MonkeyGround_findSmoothly(&result, (Words)Vector_withHeight((u128)v, getY((Vec)model->pos)));
    Puppet_setPosition(model, &point);
    return p->elapsed >= p->duration ? 2 : 0;
}
}
