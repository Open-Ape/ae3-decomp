/* matching device: -mvu0-use-vf1-vf31 enables the vector operations; -fno-gcse keeps the shared zero. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

struct Point;

/* Reference to one word of a vector. */
struct __attribute__((aligned(16))) Lane {
    Point *vec;
    s32 index;
    Lane(Point *v, s32 i) : vec(v), index(i) {}
    operator f32() const;
    const Lane &operator=(f32 f) const;
};

struct Point {
    Vec q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

struct Matrix {
    Vec row[4];
};

struct Body {
    u8 pad00[0x10];
    Vec pos;
};

struct Actor {
    u8 pad000[0x7C0];
    Body body;
    u8 pad7E0[0xA24 - 0x7E0];
    u8 active;
};

/* Layout inferred from the query result reads. */
struct Hit {
    Vec point, normal;
    s32 fields[3];
    u8 hit;
};

/* Field names follow the position blend and the wall query. */
struct Chase {
    u8 pad00[0x30];
    s128 lastEye, lastTarget;
    u8 pad50[0x44];
    Actor *actor;
    u8 ready;
    u8 pad99[7];
    Point eye;
    Vec target;
};

extern "C" {
void Matrix_construct(Matrix *);
void RigidBody_getMatrix(Body *, Matrix *);
/* matching device: the start stays a float vector and the end an integer quadword. */
void LineHit_construct(Hit *, Vec, s128, Actor *, s32, u8);
void CarCamera_step(Chase *);
}

static inline s128 insertLane(s128 v, s32 i, f32 f)
{
    v2di bits, mask = (v2di)(u128)0xFFFFFFFF;
    s32 sh = 16 - i * 4;
    /* matching device: the float bits go straight into the masking operation. */
    __asm__("pand %0,%1,%2" : "=r"(bits) : "r"(f), "r"(mask));
    /* matching device: rotate the value and the mask into the lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(bits), "+r"(mask) : "r"(sh));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (s128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, mask), bits);
}

static inline f32 extractLane(s128 v, s32 i)
{
    s128 t;
    f32 f;
    /* matching device: select the word with the EE shift register. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline Lane::operator f32() const { return extractLane((s128)vec->q, index); }

inline const Lane &Lane::operator=(f32 f) const
{
    vec->q = (Vec)insertLane((s128)vec->q, index, f);
    return *this;
}

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s128 withW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline Vec add(Vec a, Vec b)
{
    a = __builtin_mips5900_vadd(15, a, b, a);
    return a;
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec a, f32 f)
{
    return __builtin_mips5900_vmulf(15, a, f, a);
}

static inline Vec normalize(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    sq = __builtin_mips5900_vmulf(15, v, inv, v);
    return sq;
}

static inline f32 distance(Vec a, Vec b)
{
    f32 x;
    Vec d;
    d = __builtin_mips5900_vsub(15, a, b, a);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    /* matching device: extract the low word as float bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(d));
    return __builtin_sqrtf(x);
}

/* matching device: the same distance with the squared length moved through t4. */
static inline f32 distanceT4(Vec a, Vec b)
{
    f32 x;
    Vec d;
    d = __builtin_mips5900_vsub(15, a, b, a);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    register u128 bits asm("t4") = (u128)d;
    /* matching device: extract the low word as float bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(bits));
    return __builtin_sqrtf(x);
}

/* matching device: take the start by reference and build the result in vf2. */
static inline Vec lerp(const Vec &a, Vec b, f32 t)
{
    register Vec r asm("vf2") = a;
    r = __builtin_mips5900_vadd(15, r, scale(sub(b, r), t), r);
    return r;
}

static inline Vec blend(Vec a, Vec b, f32 s, f32 t)
{
    return add(scale(a, s), scale(b, t));
}

/* Places the chase camera behind the actor and keeps it out of walls. */
void CarCamera_step(Chase *self)
{
    Actor *actor = self->actor;
    if (!actor->active)
        return;
    Matrix m;
    Matrix_construct(&m);
    Body *body = &actor->body;
    RigidBody_getMatrix(body, &m);

    Point *eye = &self->eye;
    eye->q = sub(actor->body.pos, scale(normalize(scale(m.row[2], 20.0f)), 60.0f));
    (*eye)[1] = (*eye)[1] + 20.0f;
    Vec dir = normalize(sub((Vec)withW(self->lastTarget, 1.0f), self->eye.q));
    Hit hit;
    LineHit_construct(&hit, add(self->eye.q, scale(dir, 50.0f)), (s128)self->eye.q, self->actor, 4, 0);
    s32 blocked = 0;
    if (hit.hit) {
        f32 away = distance(self->eye.q, hit.point);
        self->eye.q = add(add(hit.point, scale(dir, 1.0f)), (Vec)setY((s128)(u128)0, away * 0.05f));
        blocked = 1;
    }

    Vec last = (Vec)withW(self->lastEye, 1.0f);
    /* matching device: hold the new eye in vf3 for the distance and the blends. */
    register Vec now asm("vf3") = self->eye.q;
    f32 moved = distance(now, last);
    if (blocked)
        self->eye.q = blend(now, last, 0.9f, 0.1f);
    else if (moved > 30.0f)
        self->eye.q = lerp(last, now, (moved - 30.0f) * 0.02f <? 1.0f);
    else
        self->eye.q = blend(now, last, 0.3f, 0.7f);

    self->target = add(body->pos, scale(normalize(scale(m.row[2], 20.0f)), 400.0f));
    Vec old = (Vec)withW(self->lastTarget, 1.0f);
    f32 turned = distanceT4(self->target, old);
    if (turned > 40.0f)
        self->target = lerp(old, self->target, (turned - 40.0f) * 0.02f <? 1.0f);
    else
        self->target = blend(self->target, old, 0.3f, 0.7f);
    self->ready = 1;
}
