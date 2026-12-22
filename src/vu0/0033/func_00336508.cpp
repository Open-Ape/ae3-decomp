// Finds a clear heading: turns the flat view direction by a random small angle, then in quarter turns until a ray
// 30 units long meets nothing. Returns the total turn plus half a turn.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant numerator. */
register Vec unit asm("vf0");

struct Vec4 { u128 q; };
struct Matrix { Vec4 r[4]; };
struct Hit {
    Vec point, normal;
    s32 fields[2], index;
    u8 hit;
};
struct Mover {
    struct Table {
        void *slots[2];
        u128 (*position)(Mover *);
        u128 (*direction)(Mover *);
    } *table;
};

extern "C" {
extern u8 D_00698E48[];
s32 func_0036F508(void *, s32, s32);
void func_00441F40(Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
u128 func_0044BD3C(f32, f32, f32, f32);
void func_0029023C(Hit *, u128, u128, s32, s32, s32);
}

static inline u128 pack(f32 x, f32 y)
{
    u128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline u128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = pack(x, y);
    u128 zw = pack(z, w);
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline u128 normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return (u128)__builtin_mips5900_vmulf(15, v, inv, v);
}

/* matching device: convert each packed row inline to preserve the matrix store order. */
static inline Vec row(u128 a) { return (Vec)a; }

static inline f32 pick(s32 test, f32 a, f32 b) { return test ? a : b; }

static inline u128 transform(const Matrix &m, u128 v)
{
    Vec dir = (Vec)v;
    Vec t = __builtin_mips5900_vmulbc(15, row(m.r[0].q), dir, 1, dir);
    t = __builtin_mips5900_vmaddbc(15, t, row(m.r[1].q), dir, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, row(m.r[2].q), dir, 4, t);
    return (u128)__builtin_mips5900_vmaddbc(15, t, row(m.r[3].q), dir, 8, dir);
}

/* Builds the turn in m, then copies it to out. */
static inline void rotateY(f32 angle, Matrix &m, Matrix &out)
{
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 r0 = vec4(c, 0.0f, -s, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    out = m;
}

extern "C" f32 func_00336508(Mover *self)
{
    u128 position = self->table->position(self);
    u128 dir = normalize((Vec)setY(self->table->direction(self), 0.0f));
    f32 angle = pick(func_0036F508(D_00698E48, 0, 2), 0.314159274f, -0.314159274f);
    f32 step = 1.57079637f;
    Matrix start, turn;
    Hit hit;
    rotateY(angle, turn, start);
    dir = transform(start, dir);
    rotateY(step, start, turn);
    while (angle < 6.28318548f) {
        Vec far = __builtin_mips5900_vmulf(15, (Vec)dir, 30.0f, (Vec)dir);
        func_0029023C(&hit, (u128)__builtin_mips5900_vadd(15, (Vec)position, far, far), position, 0, 1, 1);
        if (!hit.hit)
            return angle + 3.14159274f;
        angle += step;
        dir = transform(turn, dir);
    }
    return 3.14159274f;
}
