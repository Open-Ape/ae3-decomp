#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Field roles inferred from the timer, map and position updates. */
struct Name {
    s128 lo, hi;
    Name(const Name &n) { lo = n.lo; hi = n.hi; }
};
struct Matrix { s128 row[4]; Matrix(); };
struct Model { u8 pad[0x40]; s128 pos, dir; };
struct Param { u8 pad[0x60]; Name animation; };
struct Actor {
    u8 pad[0x10];
    Param *param;
    Model *model;
    u8 pad18[8];
    void *source;
    u8 pad24[0xC];
    void *map;
};
struct Timer { Model *model; f32 markers[6]; s32 count; f32 speed, inverse; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[8];
    s128 direction;
    Timer timer;
    s128 start, end;
    void *hit;
};

static inline s32 hasDirection(s128 direction)
{
    Words mask = __builtin_mips5900_pceqw((Words)direction, (Words)(s128)0);
    s128 full = (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    u64 bits = full;
    u64 n = ~bits;
    s32 result;
    /* matching device: reduce the packed comparison to a single flag. */
    asm("sltu %0,$0,%1" : "=r"(result) : "r"(n));
    return result;
}

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: interleave the two high float lanes */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: interleave the two low float lanes */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec F(s128 q) { return (Vec)q; }
static inline s128 Q(Vec v) { return (s128)v; }
static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

extern "C" {
extern const Name D_007070B0;
void *func_0030FFD0(Actor *, void *);
void func_00276538(Model *, s128);
Timer func_003138C4(Model *, const Name *, f32);
s128 func_004C1B3C(void *, s128, s128, void **);
void func_003167E0(void *, s32);
void func_003103A8(Actor *, s32);
void func_00317EB4(s128);
s32 func_00313A88(Timer *);
f32 func_00313B20(Timer *);
f32 func_00313B4C(Timer *);
void func_00276234(Model *, s128 *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_0030FDCC(Actor *, Name, Matrix);

static inline Matrix RotX(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f);
    s128 y = func_0044BD3C(0.0f, c, s, 0.0f);
    s128 z = func_0044BD3C(0.0f, -s, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    /* matching device: delay the final matrix stores until all four rows are available. */
    asm("" : "+r"(w));
    m.row[3] = w;
    return Matrix(m);
}

s32 func_0056A7BC(Action *p, s32 flags)
{
    Actor *actor = p->actor;
    Model *model = actor->model;
    if ((flags >> 1) & 1) {
        func_0030FFD0(actor, 0);
        return 1;
    }

    Timer *timer = &p->timer;
    if (!timer->model) {
        if (hasDirection(p->direction))
            func_00276538(model, p->direction);
        Timer t = func_003138C4(model, &actor->param->animation, 1.0f);
        *timer = t;
        p->start = model->pos;
        Vec dir = F(model->dir);
        Vec offset = __builtin_mips5900_vmulf(15, dir, 20.0f, dir);
        p->end = Q(__builtin_mips5900_vadd(15, F(p->start), offset, offset));
        void *map = actor->map;
        p->end = func_004C1B3C(map, p->start, p->end, &p->hit);
        void *source = actor->source;
        func_003167E0(source, 1);
        func_003103A8(actor, 2);
        func_00317EB4(p->start);
        return 0;
    }

    if (!func_00313A88(timer)) {
        f32 remaining = 1.0f - func_00313B20(timer) / func_00313B4C(timer);
        remaining *= remaining;
        s128 point = Q(blend(F(p->start), F(p->end), 1.0f - remaining));
        func_00276234(model, &point);
        func_0030FDCC(actor, D_007070B0, RotX(remaining * -1.7f));
        return 0;
    }
    func_00276234(model, &p->end);
    func_0030FFD0(actor, p->hit);
    return 2;
}
}
