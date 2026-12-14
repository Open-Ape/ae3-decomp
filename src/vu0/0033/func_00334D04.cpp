#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline u128 Q(v2di a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline f32 GetX(v4sf v) { f32 f; __asm__("sll %0,%1,0" : "=r"(f) : "r"(v)); return f; }
static inline f32 GetY(v4sf v) { return GetX((v4sf)__builtin_mips5900_prot3w((v4si)v)); }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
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

extern "C" {
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
struct Other { u8 pad[0x5D0]; Matrix m; };
struct Obj {
    s32 f0;
    void *p4;
    u8 pad8[0x64];
    Other *other;
    u8 pad70[0x10];
    s32 i80, i84;
    u8 pad88[0x18];
    v4sf vA0;
    u8 padB0[0x70];
    f32 f120;
    u8 pad124[4];
    f32 f128;
    u8 pad12C[4];
    f32 f130;
};
void func_0033A404(void *, const Matrix &);
void func_00334D04(Obj *self);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = func_0044BD3C(0.0f, c, s, 0.0f),
         r2 = func_0044BD3C(0.0f, -s, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix Scale(Vec4 s)
{
    Matrix m;
    v4sf v = F(s.q);
    m.r[0].q = Q(__builtin_mips5900_vsub(14, v, v, v));
    m.r[1].q = Q(__builtin_mips5900_vsub(13, v, v, v));
    m.r[2].q = Q(__builtin_mips5900_vsub(11, v, v, v));
    m.r[3].q = Q(vz);
    return Matrix(m);
}

void func_00334D04(Obj *self)
{
    Matrix *base = &self->other->m;
    Matrix rot = RotY(self->f120) * RotX(self->f128 * 0.523598671f);
    Matrix world = *base * rot;
    f32 ratio = (f32)self->i84 / (f32)self->i80;
    v4sf pos = F(world.r[3].q);
    v4sf v;
    v = __builtin_mips5900_vadd(15, pos, F(MakeVec4(0.0f, 1.0f, 0.0f, 0.0f)), v);
    self->f130 = GetY(pos);
    v = __builtin_mips5900_vadd(15, v, self->vA0, v);
    world.r[3].q = Q(v);
    f32 s = ratio * 0.5f + 1.0f;
    Matrix sc = Scale(Vec4(MakeVec4(s, 1.0f, s, 0.0f)));
    Matrix out = world * sc;
    func_0033A404(self->p4, out);
}
