/* Picks a random goal point between the body and its target node. */
#include "common.h"
#include "m2c_ee_packed.h"
#include "random_range.h"
#include "game/entity/parts.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

static inline Vec F(s128 v) { return (Vec)v; }
static inline s128 Q(Vec v) { return (s128)v; }

/* Four rows; the last one holds the position. */
struct Vec4 {
    s128 q;
};
struct Matrix {
    Vec4 r[4];
};

/* Layouts inferred from the accesses below. */
namespace {

struct Target {
    u8 pad[0x360];
    f32 percent;
};
struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
};
struct Action {
    u8 pad[0x68];
    f32 progress;
    Body *body;
    u8 pad70[0xC];
    s32 level;
    s32 state;
    f32 power;
    u8 pad88[8];
    s128 goal;
};

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s128 setW(s128 v, f32 w)
{
    s128 hi;
    /* matching device: pack Z beside the new W without converting the float. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_prot3w(hi), v);
}

static inline s128 normalize(s128 v)
{
    /* matching device: vf0 supplies the constant numerator. */
    register Vec unit asm("vf0");
    Vec d;
    /* matching device: load one copy for the squared length and a second one to scale, in this
       order, before the length calculation starts. */
    asm("qmtc2 %1,%0" : "=j"(d) : "r"(v));
    asm volatile("" : "+j"(v));
    Vec u = F(v);
    asm("" : "+j"(d) : "j"(u));
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return Q(__builtin_mips5900_vmulf(15, u, inv, u));
}

/* Turns a direction by the three axis rows. */
static inline Vec turn(const Matrix &m, Vec p)
{
    /* t and o only fill the unused pass-through operand; every lane is written */
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    o = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, o);
    return o;
}

static inline f32 clamp(f32 value, f32 low, f32 high)
{
    /* matching device: the EE min and max instructions. */
    asm("max.s %0,%0,%1" : "+f"(value) : "f"(low));
    asm("min.s %0,%0,%1" : "+f"(value) : "f"(high));
    return value;
}

}

extern "C" {
extern const s128 D_007128C0; /* "monkey" */
extern s32 currentPlayer;
Entity *AimTarget_getEntity(Action *);
f32 catching_getParryThreshold(Body *, s32, f32);
void Matrix_construct(Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);
}

static inline Matrix rotateY(f32 angle)
{
    Matrix m;
    Matrix_construct(&m);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 r0 = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    s128 r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    s128 r2 = simd_Vector_make(s, 0.0f, c, 0.0f);
    s128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

extern "C" void CatchTarget_Monkey_beginParry(Action *self)
{
    Entity *root = AimTarget_getEntity(self);
    MonkeyPart *monkey = (MonkeyPart *)root->query(D_007128C0);
    self->state = monkey->virtual_18((void *)currentPlayer);
    if (self->state) {
        Target *target = (Target *)monkey->record();
        if (target) {
            s32 level = self->level;
            self->power = catching_getParryThreshold(self->body, level, clamp(target->percent * 0.01f, 0.0f, 1.0f));
        }
        f32 left = 1.0f - self->progress;
        Entity *goal = AimTarget_getEntity(self);
#ifdef VERSION_SCPS_15096
        /* matching device: hold the base point in s0 across the calls below. */
        register Vec base asm("s0") = (Vec)setY(self->body->position, self->body->height);
#else
        s128 base = setY(self->body->position, self->body->height);
#endif
        Vec delta = __builtin_mips5900_vsub(15, (Vec)(u128)goal->position, (Vec)base, (Vec)base);
        s128 flat = setY((s128)delta, 0.0f);
        /* matching device: hold the direction in s5 across the calls below. */
        register Vec dir asm("s5") = (Vec)normalize(flat);
        /* a random point towards the target, 5 to 35 units away; the spread narrows with progress */
        f32 distance = randomUpTo(left) * 30.0f + 5.0f;
        f32 range = (left + 1.0f) * 1.5707961f;
        Matrix m = rotateY(randomRange(-range, range));
        Vec step = __builtin_mips5900_vmulf(15, dir, distance, dir);
        Vec turned = turn(m, step);
        Vec p = __builtin_mips5900_vadd(15, (Vec)base, turned, (Vec)base);
        self->goal = setW((s128)p, 1.0f);
    }
}
