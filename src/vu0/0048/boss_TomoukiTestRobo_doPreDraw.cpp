/* matching device: enable VU0 operations for matrix scaling. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: interleave the X and Y lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: interleave the Z and W lanes. */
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

struct Model {
    u8 pad0[0x80];
    u128 f80;
};

struct boss_TomoukiTestRobo {
    u8 pad0[0xE0];
    Model *fE0;
    u8 padE4[0x1C];
    u128 f100;
    u8 pad110[0x80];
    void *f190;
    u8 pad194[4];
    f32 f198;
    f32 f19C;
    u8 pad1A0[0x60];
    void **f200;
    u8 pad204[0x18DC];
    u8 f1AE0[0x10];
};

extern char D_006C1840[];
extern const char *D_00631240[];

extern "C" {
s128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
int func_0010F894(Model *);
Matrix func_00105710(void *, const char *);
s32 func_00267F8C(void *, Matrix *);
void func_00276538(Model *, u128);
void func_00246604(void *);
void boss_TomoukiTestRobo_doPreDraw(boss_TomoukiTestRobo *self);
}

struct Rows {
    v4si x, y, z;
    v4sf w;
};
extern "C" void func_00441F40(Rows *);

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
        /* matching device: read the unit W vector directly from vf0. */
        register v4sf vz asm("vf0");
        r[3] = vz;
        return *this;
    }
};

static inline M44 Scale(f32 s)
{
    ScaleMatrix m;
    M44 t;
    func_00441F40((Rows *)&m);
    u128 v = func_0044BD3C(s, s, s, 0);
    /* matching device: initialize the scale matrix with the VU constant. */
    register v4sf vz asm("vf0");
    m.scale((v4sf)v);
    t.r3 = vz;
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

static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f), r1 = func_0044BD3C(-s, c, 0.0f, 0.0f),
         r2 = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix &multiply(Matrix *out, Matrix a, const Matrix &b)
{
    func_00441F40((Rows *)out);
    func_00441F70(out, &a, &b);
    return *out;
}

void boss_TomoukiTestRobo_doPreDraw(boss_TomoukiTestRobo *self)
{
    M44 product;
    func_00246604(self->f1AE0);
    void *mdl = (void *)func_0010F894(self->fE0);
    void **&arr = self->f200;
    for (s32 i = 0; i < 9; i++) {
        void **items = arr;
        /* matching device: load the entries before scaling the joint index. */
        __asm__("" : "+r"(items), "+r"(i));
        void *p = *(void **)((u8 *)items + ((u32)i << 2));

        Matrix m = func_00105710(mdl, D_00631240[i]);
        func_00267F8C(p, &m);
    }
    func_00276538(self->fE0, self->f100);
    self->fE0->f80 = MakeVec4(1.1f, 1.0f, 1.1f, 0.0f);
    Matrix m = multiply((Matrix *)&product, func_00105710((void *)func_0010F894(self->fE0), D_006C1840), RotZ(self->f198)) * Scale(self->f19C);
    func_00267F8C(self->f190, &m);
}
