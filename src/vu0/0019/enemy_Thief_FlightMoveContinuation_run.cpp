/* Picks a spot for a move: turns the flat direction away from the origin by a random angle within half a turn, goes
   20 units along it, snaps the point to the ground and starts the mover. Layout inferred from the accesses. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec asVec(s128 q) { return (Vec)q; }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

/* Replaces the Y lane while keeping X, Z and W. */
static inline s128 withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(zw, xy);
}

/* The squared length and the result share one variable. */
static inline Vec normalize(s128 q)
{
    Vec v = (Vec)q, d = (Vec)q;
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: form the two pairs in integer registers before the final vector pack. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Row { s128 q; };
struct Matrix {
    Row r[4];
    Matrix();
};
struct Params {
    u8 pad0[0x1F8];
    f32 unk1F8;
    u8 pad1FC[4];
    f32 speed;
    u8 pad204[4];
    f32 angleDegrees;
};
struct Model {
    u8 pad0[0x40];
    Vec pos;
};
struct Actor {
    u8 pad0[0x38];
    Params *params;
    Model *model;
    u8 pad40[0x430 - 0x40];
    u8 mover[0x4B4 - 0x430];
    u8 steps[0x704 - 0x4B4];
    void *origin;
    u8 pad708[8];
    s128 target;
};

extern "C" {
extern u8 gameRandom[];
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Random_nextFloat(void *);
s128 thief_findGround(const s128 *);
void enemy_Move_begin(void *, f32, f32, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
s128 entity_getNearestTargetPoint(void *, s128);
void enemy_Thief_FlightMoveContinuation_run(void *, void *, Actor *self);
}

static inline Matrix rotateY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    s128 r0 = pack(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Vec apply(const Matrix &m, Vec p)
{
    Vec t;
    t = __builtin_mips5900_vmulbc(15, asVec(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, asVec(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, asVec(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, asVec(m.r[3].q), p, 8, t);
}

void enemy_Thief_FlightMoveContinuation_run(void *, void *, Actor *self)
{
    s128 pos = (s128)self->model->pos;
    s128 origin = entity_getNearestTargetPoint(self->origin, pos);
    Vec dir = normalize(withY(sub((Vec)pos, (Vec)origin), 0.0f));
    f32 angle = Random_nextFloat(gameRandom) * 3.141592741f - 1.570796371f;
    Matrix m = rotateY(angle);
    Vec sum = add(self->model->pos, scale(apply(m, dir), 20.0f));
    s128 point = (s128)sum;
    self->target = thief_findGround(&point);
    /* matching device: read the second argument before the call to order the parameter loads. */
    f32 unk1F8 = self->params->unk1F8;
    enemy_Move_begin(self->mover, self->params->speed * 2.0f, unk1F8, self->params->angleDegrees * 0.01745329052f);
    enemy_ActionMachine_dispatch(self->steps, 3);
}
