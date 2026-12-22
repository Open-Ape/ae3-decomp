#include "common.h"

/* matching device: VU0 interpolates the two neighbouring path points. */
typedef float Vec __attribute__((vector_size(16)));

struct Matrix { s128 row[4]; Matrix(); };
struct Name {
    s128 lo, hi;
    Name(const Name &n) { lo = n.lo; hi = n.hi; }
};
struct State { s32 first, second; };
struct Timer { s32 words[10]; };
struct Model { u8 pad[0x50]; s128 dir; u8 gap[0xBD]; u8 flag; };
struct Owner { u8 pad[0x14]; Model *model; };

/* Inferred from the point indexing, the mover and the three adjacent effect handles. */
struct Action {
    void *vt;
    Owner *owner;
    State state;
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
extern const State D_00706768;
extern f32 D_00635488;
void func_0016525C(s32 *, s32);
void func_00276234(Model *, const Vec *);
f32 func_00276580(Model *);
void func_0030FDCC(Owner *, Name, Matrix);
f32 func_00313B20(Timer *);
f32 func_00313B34(Timer *, s32);
s32 func_00316174(Action *, s32);
f32 func_00359E48(s128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_004748AC(Vec, Vec);
void func_005653D8(Action *);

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
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = func_0044BD3C(c, s, 0.0f, 0.0f);
    s128 y = func_0044BD3C(-s, c, 0.0f, 0.0f);
    s128 z = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    /* matching device: delay the final matrix stores until all four rows are available. */
    asm("" : "+r"(w));
    m.row[3] = w;
    return Matrix(m);
}

s32 func_00564D24(Action *p, s32 arg)
{
    f32 dt = D_00635488;
    Model *model = p->owner->model;
    if (p->elapsed <= 0.0f) {
        Vec a = p->path[p->index];
        Vec b = p->path[p->index + 1];
        Vec d = __builtin_mips5900_vsub(15, a, b, a);
        p->duration = __builtin_sqrtf(func_004748AC(d, d)) / p->speed;
    }
    p->elapsed += dt;
    f32 left = p->duration - p->elapsed;
    Timer *timer = &p->timer;
    f32 end = func_00313B34(timer, 2);
    if (left <= end - func_00313B20(timer))
        model->flag = 0;
    if (p->elapsed < p->duration) {
        f32 t = p->elapsed / p->duration;
        t = (t + t - t * t) * 0.25f + 0.5f;
        Vec a = p->path[p->index];
        Vec b = p->path[p->index + 1];
        a = __builtin_mips5900_vmulf(15, a, 1.0f - t, a);
        b = __builtin_mips5900_vmulf(15, b, t, b);
        Vec pos = __builtin_mips5900_vadd(15, a, b, a);
        func_00276234(model, &pos);
        Owner *owner = p->owner;
        Model *current = owner->model;
        f32 dir = func_00359E48(model->dir);
        f32 d = dir - func_00276580(current);
        f32 delta;
        if (d < 0.0f) {
            f32 n = d - 3.1415927f;
            delta = n - Whole(n / 6.2831855f) * 6.2831855f + 3.1415927f;
        } else {
            f32 n = d + 3.1415927f;
            delta = n - Whole(n / 6.2831855f) * 6.2831855f - 3.1415927f;
        }
        p->angle = Lerp(p->angle, Clamp(delta * -30.0f, -0.7853982f, 0.7853982f), 0.075f);
        func_0030FDCC(owner, D_00706720, RotZ(p->angle));
        func_005653D8(p);
        return 0;
    }
    func_0016525C(&p->effects[0], 1);
    func_0016525C(&p->effects[1], 1);
    func_0016525C(&p->effects[2], 1);
    State state, copy;
    state = D_00706768;
    p->state = state;
    copy = state;
    return func_00316174(p, arg);
}
}
