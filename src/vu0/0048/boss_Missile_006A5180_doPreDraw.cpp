#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use the fixed VU basis vector. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack each pair of scalar lanes separately. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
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

struct boss_Missile_006A5180 {
    u8 pad0[0x158];
    void *f158;
    void *f15C;
    f32 f160;
    f32 f164;
    u8 pad168[0xB8];
    u128 f220;
};
extern "C" {
s128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
s32 func_00267F8C(void *, Matrix *);
Matrix *func_0047DAE4(Matrix *, u128);
void boss_Missile_006A5180_doPreDraw(boss_Missile_006A5180 *self);
}
struct Rows {
    v2di x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
extern "C" void func_00441F40(Rows *);
static inline u128 SetY(u128 v, f32 y)
{
    v4si t;
    /* matching device: replace the Y lane while preserving the upper pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}
static inline Matrix Translate(u128 t)
{
    Matrix m;
    return *func_0047DAE4(&m, t);
}
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    /* matching device: prepare input matrix addresses before the destination. */
    register const Matrix *lhs asm("a1") = &a;
    register const Matrix *rhs asm("a2") = &b;
    register Matrix *dst asm("a0") = &r;
    __asm__("" : "+r"(lhs), "+r"(rhs), "+r"(dst));
    func_00441F70(dst, lhs, rhs);
    return r;
}
static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}
struct M44 {
    v4sf r0, r1, r2, r3;
};
struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix() {}
    ScaleMatrix &scale(v4sf s)
    {
        v4sf z = __builtin_mips5900_vsub(11, s, s, s);
        v4sf x = __builtin_mips5900_vsub(14, s, s, s);
        s = __builtin_mips5900_vsub(13, s, s, s);
        r[1] = s;
        r[0] = x;
        r[2] = z;
        r[3] = vz;
        return *this;
    }
};
static inline M44 Scale(u128 v)
{
    ScaleMatrix m;
    M44 t;
    func_00441F40((Rows *)&m);
    t.r3 = vz;
    m.scale((v4sf)v);
    t.r0 = m.r[0];
    t.r1 = m.r[1];
    t.r2 = m.r[2];
    return t;
}
static inline Matrix operator*(const Matrix &a, const M44 &b)
{
    Matrix r;
    func_00441F70(&r, &a, (const Matrix *)&b);
    return r;
}
void boss_Missile_006A5180_doPreDraw(boss_Missile_006A5180 *self)
{
    {
        Matrix m = Translate(SetY(self->f220, 0.1f)) * RotY(self->f164) * Scale(MakeVec4(self->f160, 1.0f, self->f160, 0.0f));
        func_00267F8C(self->f15C, &m);
    }
    {
        Matrix m = Translate(SetY(self->f220, 0.1f)) * RotY(-self->f164) * Scale(MakeVec4(4.0f, 1.0f, 4.0f, 0.0f));
        func_00267F8C(self->f158, &m);
    }
}
