#include "common.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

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
void *monkeyBody_findTriangle(Actor *, void *);
void Puppet_setDirection(Model *, s128);
Timer MonkeyMotion_construct(Model *, const Name *, f32);
s128 navTriangle_followLine(void *, s128, s128, void **);
void senses_reset(void *, s32);
void monkeyBody_setMood(Actor *, s32);
void monkey_playHurtSounds(s128);
s32 MonkeyMotion_isOver(Timer *);
f32 MonkeyMotion_getTime(Timer *);
f32 MonkeyMotion_getLength(Timer *);
void Puppet_setPosition(Model *, s128 *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);
void monkeyBody_turnJoint(Actor *, Name, Matrix);

static inline Matrix RotX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f);
    s128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    s128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    s128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    /* matching device: delay the final matrix stores until all four rows are available. */
    asm("" : "+r"(w));
    m.row[3] = w;
    return Matrix(m);
}

/* Pushes a flying monkey up to 20 units after a hit; its body is strongly tilted at first and upright again when the
 * hurt motion ends. */
s32 monkey_FlyingHurtProcess_update(Action *p, s32 flags)
{
    Actor *actor = p->actor;
    Model *model = actor->model;
    if ((flags >> 1) & 1) {
        monkeyBody_findTriangle(actor, 0);
        return 1;
    }

    Timer *timer = &p->timer;
    if (!timer->model) {
        if (differentName(p->direction, 0))
            Puppet_setDirection(model, p->direction);
        Timer t = MonkeyMotion_construct(model, &actor->param->animation, 1.0f);
        *timer = t;
        p->start = model->pos;
        Vec dir = F(model->dir);
        Vec offset = __builtin_mips5900_vmulf(15, dir, 20.0f, dir);
        p->end = Q(__builtin_mips5900_vadd(15, F(p->start), offset, offset));
        void *map = actor->map;
        p->end = navTriangle_followLine(map, p->start, p->end, &p->hit);
        void *source = actor->source;
        senses_reset(source, 1);
        monkeyBody_setMood(actor, 2);
        monkey_playHurtSounds(p->start);
        return 0;
    }

    if (!MonkeyMotion_isOver(timer)) {
        f32 remaining = 1.0f - MonkeyMotion_getTime(timer) / MonkeyMotion_getLength(timer);
        remaining *= remaining;
        s128 point = Q(blend(F(p->start), F(p->end), 1.0f - remaining));
        Puppet_setPosition(model, &point);
        monkeyBody_turnJoint(actor, D_007070B0, RotX(remaining * -1.7f));
        return 0;
    }
    Puppet_setPosition(model, &p->end);
    monkeyBody_findTriangle(actor, p->hit);
    return 2;
}
}
