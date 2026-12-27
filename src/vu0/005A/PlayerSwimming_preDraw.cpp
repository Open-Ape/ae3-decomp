#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline v4sf Scale(v4sf v, f32 t)
{
    return __builtin_mips5900_vmulf(15, v, t, v);
}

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

static inline u128 SetW(u128 v, f32 w)
{
    v4si tmp;
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (u128)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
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

struct Pair {
    f32 v[2];
    Pair(f32 a, f32 b) { v[0] = a; v[1] = b; }
};

struct Owner {
    u8 pad0[0xE0];
    v4sf fE0;
    u8 padF0[0x120];
    u128 f210;
    u8 pad220[0x2C];
    f32 f24C;
    u8 pad250[0xF4];
    f32 f344;
    u8 pad348[0x118];
    f32 f460;
    u8 pad464[0xDC];
    v4sf f540;
};

struct Target {
    u8 pad0[0x30];
    u128 f30;
};

struct Self {
    u8 pad0[0x20];
    Owner *owner;
    u8 pad24[0x98];
    u8 fBC[0x14];
    v4sf out[2];
};

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
u128 Vector_withHeight(u128, f32);
s32 EffectHandle_isAlive(void *);
Target *EffectHandle_placement(void *);
void PlayerSwimming_preDraw(Self *self);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline v4sf Apply(const Matrix &m, v4sf p)
{
    v4sf t;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), p, 8, t);
}

/* Before drawing, positions the live ripple at water level and supplies two perpendicular directions for the water jets. */
void PlayerSwimming_preDraw(Self *self)
{
    Owner *o = self->owner;
    v4sf pos = __builtin_mips5900_vadd(15, o->f540, Scale(o->fE0, 2.0f), pos);
    f32 k = o->f24C;
    u128 a = Vector_withHeight(o->f210, k);
    pos = __builtin_mips5900_vadd(15, pos, Scale(Scale(F(a), o->f460), 4.0f), pos);
    u128 b = Vector_withHeight(Q(pos), o->f344);
    if (EffectHandle_isAlive(self->fBC))
        EffectHandle_placement(self->fBC)->f30 = SetW(b, 1.0f);
    Pair angles = ({ Pair t(1.570796132f, -1.570796132f); t; });
    for (s32 i = 0; i < 2; i++) {
        Matrix m = RotY(angles.v[i]);
        self->out[i] = Apply(m, o->fE0);
    }
}
