/* matching device: -mvu0-use-vf1-vf31 for launch velocity. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack pairs of floating lanes before combining the vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Name {
    u128 a, b;
    Name(const char *s) throw();
};

struct Self {
    u8 pad0[0x200];
    s32 f200;
    u8 pad204[0x2C];
    f32 speed;
    u8 pad234[0x24];
    f32 life;
    f32 timers[3];
};

extern "C" {
extern f32 D_00635488;
extern u8 D_00698E48[];
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0036F548(void *, f32, f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_002C6E78(Self *);
void *func_002C4048(Name, const char *, s32, Matrix *, u128, f32);
void func_0036252C(Name, u128, s32, s32, s32, s32, s32, f32);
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

extern "C" void func_002C705C(Self *self)
{
    if (self->life < 0.0f)
        return;
    self->life -= D_00635488;
    u8 *time = (u8 *)self, *vec = (u8 *)self;
    s32 n;
    func_002C6E78(self);
    for (n = 0; n < 3; n++) {
        f32 &timer = *(f32 *)(time + 0x25C);
        if (timer < 0.0f) {
            Matrix m;
            m = RotX(func_0036F548(D_00698E48, -1.0f, 1.0f) * 3.1415927f)
                * RotY(func_0036F548(D_00698E48, -1.0f, 1.0f) * 3.1415927f);
            m.r[3].q = *(u128 *)(vec + 0x1C0);
            f32 k = self->speed * func_0036F548(D_00698E48, 0.8f, 1.2f) * 0.0222222209f;
            v4sf dir = (v4sf)*(u128 *)(vec + 0x190);
            u128 velocity = (u128)__builtin_mips5900_vmulf(15, dir, k, dir);
            func_002C4048(Name("metal_canon"), "mgs_grenade", self->f200, &m, velocity, 3.0f);
            func_0036252C(Name("MGS_ms_granada_out"), *(u128 *)(vec + 0x1C0), 0x40, 0x40, 0, 0, 0, 1.0f);
            timer = 1.0f;
        }
        timer -= D_00635488;
        vec += 16;
        time += 4;
    }
}
