/* matching device: -mvu0-use-vf1-vf31 for the matrix and vector operations. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack x and y from scalar registers. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack z and w from scalar registers. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

/* Layout inferred from two direct child updates followed by five indexed updates. */
struct Obj {
    u8 pad[0x80];
    Vec4 dir[2], pos[2], origin, forward, extra;
    void *child[7];
};

extern "C" {
void Puppet_setPosition(void *, s128 *);
void Puppet_setDirection(s32, s128);
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = (u128)simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = (u128)simd_Vector_make(s, 0.0f, c, 0.0f), r3 = (u128)simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline v4sf operator*(const Matrix &m, const Vec4 &p)
{
    v4sf t = F(p.q), o = t;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), F(p.q), 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), F(p.q), 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), F(p.q), 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), F(p.q), 8, o);
    return o;
}

/* matching device: use the constant vf0 basis for normalization and the up vector. */
register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline void update(Obj *self, Matrix &basis)
{
    self->forward.q = Q(RotY(0.0031415927223861217f) * self->forward);
    v4sf front = normalized(F(self->forward.q));
    self->forward.q = Q(front);
    v4sf up;
    /* matching device: reserve a scratch vector. Define xzw with the subtraction
     * and y with the addition before reading any of its lanes. */
    asm("" : "=j"(up));
    up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    v4sf side = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(up, front), front, up);
    side = __builtin_mips5900_vmulbc(8, vz, vz, 1, side);
    basis.r[0].q = Q(side);
    basis.r[1].q = Q(up);
    basis.r[2].q = Q(front);
    basis.r[3] = self->origin;
    s128 p = (s128)Q(basis * self->pos[0]);
    Puppet_setPosition(self->child[0], &p);
    Puppet_setDirection((s32)self->child[0], (s128)Q(basis * self->dir[0]));
    s128 q = (s128)Q(basis * self->pos[1]);
    Puppet_setPosition(self->child[1], &q);
    Puppet_setDirection((s32)self->child[1], (s128)Q(basis * self->dir[1]));
}

extern "C" v4sf *Matrix_multiply(v4sf *, v4sf *, v4sf *);
static inline Matrix operator*(Matrix &a, Matrix &b)
{
    Matrix out;
    Matrix_multiply((v4sf *)out.r, (v4sf *)a.r, (v4sf *)b.r);
    return out;
}

/* Lets six monkeys move in a circle around the first one, 60 degrees apart from each other; called once per frame. */
extern "C" void mgsTitleScreen_circleGroup(Obj *self)
{
    Matrix basis;
    update(self, basis);
    for (int i = 0; i < 5; ++i) {
        f32 t = (i + 1) * 0.1666666567325592f;
        Matrix local = RotY((t + t) * 3.1415927410125732f);
        s128 p = (s128)Q((basis * local) * self->pos[1]);
        Puppet_setPosition(self->child[i + 2], &p);
        Puppet_setDirection((s32)self->child[i + 2], (s128)Q((basis * local) * self->dir[1]));
    }
}
