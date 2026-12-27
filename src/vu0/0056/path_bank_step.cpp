#include "common.h"
#include "game/types.h"

/* matching device: VU0 interpolates the two neighbouring path points. */
typedef float Vec __attribute__((vector_size(16)));

struct Matrix { s128 row[4]; Matrix(); };
struct Name {
    s128 lo, hi;
    Name(const Name &n) { lo = n.lo; hi = n.hi; }
};
struct Timer { s32 words[10]; };
struct Model { u8 pad[0x50]; s128 dir; u8 gap[0xBD]; u8 flag; };
struct Owner { u8 pad[0x14]; Model *model; };

/* Inferred from the point indexing, the mover and the three adjacent effect handles. */
struct Action {
    void *vt;
    Owner *owner;
    MethodPointer state;
    u8 gap[0x50];
    f32 speed;
    Vec path[16];
    s32 pad;
    s32 index;
    Timer timer;
    s32 effects[3];
    u8 gap1AC[0xB4];
    f32 angle, duration, elapsed;
};
extern "C" {
extern const Name D_00706720;
extern const MethodPointer monkey_HoverProcess_Step_Land;
extern f32 game_pictureTime;
void EffectHandle_stop(s32 *, s32);
void Puppet_setPosition(Model *, const Vec *);
f32 Puppet_getAngle(Model *);
void monkeyBody_turnJoint(Owner *, Name, Matrix);
f32 MonkeyMotion_getTime(Timer *);
f32 MonkeyMotion_getTriggerTime(Timer *, s32);
s32 monkeyProcess_update(Action *, s32);
f32 angleOfDirection(s128);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 Vector_dot(Vec, Vec);
void monkey_HoverProcess_moveEffects(Action *);

/* matching device: truncate without leaving the FPU. */
static inline f32 Whole(f32 x)
{
    f32 n;
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(n) : "f"(x));
    return n;
}

/* matching device: one-instruction limits keep the clamp in one register. */
static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 Clamp(f32 v, f32 lo, f32 hi) { return Min(Max(v, lo), hi); }
static inline f32 Lerp(f32 a, f32 b, f32 t) { return a * (1.0f - t) + b * t; }

static inline Matrix RotZ(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = simd_Vector_make(c, s, 0.0f, 0.0f);
    s128 y = simd_Vector_make(-s, c, 0.0f, 0.0f);
    s128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    s128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    /* matching device: delay the final matrix stores until all four rows are available. */
    asm("" : "+r"(w));
    m.row[3] = w;
    return Matrix(m);
}

/* Step of the attack in flight in which the monkey slows down on the last straight part and then loses its trail and
 * jets. */
s32 monkey_HoverProcess_slowDown(Action *p, s32 arg)
{
    f32 dt = game_pictureTime;
    Model *model = p->owner->model;
    if (p->elapsed <= 0.0f) {
        Vec a = p->path[p->index];
        Vec b = p->path[p->index + 1];
        Vec d = __builtin_mips5900_vsub(15, a, b, a);
        p->duration = __builtin_sqrtf(Vector_dot(d, d)) / p->speed;
    }
    p->elapsed += dt;
    f32 left = p->duration - p->elapsed;
    Timer *timer = &p->timer;
    f32 end = MonkeyMotion_getTriggerTime(timer, 2);
    if (left <= end - MonkeyMotion_getTime(timer))
        model->flag = 0;
    if (p->elapsed < p->duration) {
        f32 t = p->elapsed / p->duration;
        t = (t + t - t * t) * 0.25f + 0.5f;
        Vec a = p->path[p->index];
        Vec b = p->path[p->index + 1];
        a = __builtin_mips5900_vmulf(15, a, 1.0f - t, a);
        b = __builtin_mips5900_vmulf(15, b, t, b);
        Vec pos = __builtin_mips5900_vadd(15, a, b, a);
        Puppet_setPosition(model, &pos);
        Owner *owner = p->owner;
        Model *current = owner->model;
        f32 dir = angleOfDirection(model->dir);
        f32 d = dir - Puppet_getAngle(current);
        f32 delta;
        if (d < 0.0f) {
            f32 n = d - 3.1415927f;
            delta = n - Whole(n / 6.2831855f) * 6.2831855f + 3.1415927f;
        } else {
            f32 n = d + 3.1415927f;
            delta = n - Whole(n / 6.2831855f) * 6.2831855f - 3.1415927f;
        }
        p->angle = Lerp(p->angle, Clamp(delta * -30.0f, -0.7853982f, 0.7853982f), 0.075f);
        monkeyBody_turnJoint(owner, D_00706720, RotZ(p->angle));
        monkey_HoverProcess_moveEffects(p);
        return 0;
    }
    EffectHandle_stop(&p->effects[0], 1);
    EffectHandle_stop(&p->effects[1], 1);
    EffectHandle_stop(&p->effects[2], 1);
    MethodPointer state, copy;
    state = monkey_HoverProcess_Step_Land;
    p->state = state;
    copy = state;
    return monkeyProcess_update(p, arg);
}
}
