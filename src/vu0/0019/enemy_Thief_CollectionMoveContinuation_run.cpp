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

register v4sf vz asm("vf0");

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Params {
    u8 pad0[0x1F8];
    f32 f1F8;
    u8 pad1FC[4];
    f32 f200;
    u8 pad204[4];
    f32 f208;
};

struct Body {
    u8 pad0[0x38];
    Params *params;
    u8 pad3C[0x430 - 0x3C];
    u8 unk430[0x4B4 - 0x430];
    u8 unk4B4[0x710 - 0x4B4];
    u128 unk710;
    u8 pad720[0x10];
    v4sf unk730;
};

extern "C" {
extern u8 gameRandom[];
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Random_nextFloat(void *);
u128 thief_findGround(v4sf *);
void enemy_Move_begin(void *, f32, f32, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
void enemy_Thief_CollectionMoveContinuation_run(void *, void *, Body *b);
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

static inline v4sf Forward(const Matrix &m)
{
    v4sf p, t;
    p = __builtin_mips5900_vsub(11, vz, vz, p);
    p = __builtin_mips5900_vaddbc(4, vz, vz, 8, p);
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), p, 8, t);
}

/* Continues gathering items by picking another ground target within 30 horizontal units of the collection center. */
void enemy_Thief_CollectionMoveContinuation_run(void *, void *, Body *b)
{
    f32 angle = Random_nextFloat(gameRandom) * 6.283185482f;
    Matrix m = RotY(angle);
    v4sf dir = __builtin_mips5900_vmulf(15, Forward(m), 30.0f, dir);
    dir = __builtin_mips5900_vmulf(15, dir, Random_nextFloat(gameRandom), dir);
    v4sf p = __builtin_mips5900_vadd(15, b->unk730, dir, p);
    b->unk710 = thief_findGround(&p);
    enemy_Move_begin(b->unk430, b->params->f200, b->params->f1F8, b->params->f208 * 0.01745329052f);
    enemy_ActionMachine_dispatch(b->unk4B4, 3);
}
