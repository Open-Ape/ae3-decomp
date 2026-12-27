/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"
#include "m2c_ee_packed.h"
#include "game/entity/SaruCar2Entity.h"

typedef float Vec __attribute__((vector_size(16)));

struct Matrix;
extern "C" void Matrix_construct(Matrix *);
struct Matrix {
    s128 row[4];
    Matrix() { Matrix_construct(this); }
};
struct Key { s128 pos; f32 quat[4]; f32 scale[4]; };
struct Motion {
    virtual void a() = 0;
    virtual void b() = 0;
    virtual void c() = 0;
    virtual void d() = 0;
    virtual void e() = 0;
    virtual void f() = 0;
    virtual f32 duration() = 0;
    virtual void sample(Key *, s32, f32) = 0;
};

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
f32 saruCar_angleOfXZ(f32, f32);
f32 saruCar_angleDifference(f32, f32);
}

static inline Vec asVec(s128 v) { return (Vec)v; }
static inline f32 wrap(f32 value, f32 period)
{
    f32 q = value / period;
    /* matching device: truncate the period count in the floating-point unit. */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}
static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: read the low word of a quadword register as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 getX(s128 v) { return low(v); }
static inline f32 getZ(s128 v) { return low(m2c_ee_pcpyud(v, 0)); }
static inline void sample(SaruCar2Entity *self, Key *key, f32 time)
{
    f32 t = wrap(time, (*(Motion **)self->path)->duration());
    (*(Motion **)self->path)->sample(key, 0x111, t);
}
static inline Matrix rotation(s128 q)
{
    Matrix tmp;
    return *Matrix_fromQuaternion(&tmp, q);
}
static inline s128 point(const Matrix &m, s128 v)
{
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, asVec(m.row[0]), asVec(v), 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, asVec(m.row[1]), asVec(v), 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, asVec(m.row[2]), asVec(v), 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, asVec(m.row[3]), asVec(v), 8, o);
    return (s128)o;
}
static inline f32 heading(s128 v) { return saruCar_angleOfXZ(getX(v), getZ(v)); }

/* How far the animated heading turns between now and a moment later. */
extern "C" f32 SaruCar2Entity_getPathTurn(SaruCar2Entity *self, f32 time)
{
    Matrix later;
    f32 next = time + 0.2f;
    Matrix now;
    Key key;
    sample(self, &key, time);
    now = rotation(simd_Vector_make(key.quat[0], key.quat[1], key.quat[2], key.quat[3]));
    sample(self, &key, next);
    later = rotation(simd_Vector_make(key.quat[0], key.quat[1], key.quat[2], key.quat[3]));
    s128 forward = m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f);
    s128 a = point(now, forward);
    s128 b = point(later, forward);
    f32 first = heading(a);
    return saruCar_angleDifference(first, heading(b));
}
