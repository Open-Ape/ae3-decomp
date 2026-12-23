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

struct boss_MissileLauncher {
    u8 pad0[0xF0];
    v4sf fF0;
    u8 pad100[0x20];
    f32 f120;
    s32 f124;
    f32 f128;
    f32 f12C;
    s32 f130;
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
extern u8 D_00698E48[];
u128 func_00108830(boss_MissileLauncher *);
f32 func_0036F548(void *, f32, f32);
u128 func_00468E24(Matrix *, u128);
void *func_0041B800(u32);
void boss_Missile_006A5180_construct(void *, u128, u128, s32);
void Entity_kill(boss_MissileLauncher *);
void boss_MissileLauncher_doUpdate(boss_MissileLauncher *self);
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

void boss_MissileLauncher_doUpdate(boss_MissileLauncher *self)
{
    if (self->f12C <= 0.0f) {
        self->f124--;
        self->f12C = self->f128;
        u128 p = func_00108830(self);
        if (self->f124) {
            Matrix m = RotY(func_0036F548(D_00698E48, 0, 100));
            u128 offset = func_00468E24(&m, MakeVec4(0, 0, 40, 0));
            p = Q(__builtin_mips5900_vadd(15, F(p), F(offset), F(p)));
        }
        void *child = func_0041B800(0x4C0);
        v4sf up = F(MakeVec4(0, 30, 0, 0));
        boss_Missile_006A5180_construct(child, Q(__builtin_mips5900_vadd(15, self->fF0, up, up)), p, self->f130);
        if (self->f124 <= 0)
            Entity_kill(self);
    }
    self->f12C -= self->f120;
}
