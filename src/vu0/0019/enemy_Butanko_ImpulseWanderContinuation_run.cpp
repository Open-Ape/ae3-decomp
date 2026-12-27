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

struct Self {
    u8 pad0[0x10];
    u8 f10[0x1C];
    Params *params;
    Params *f30;
    u8 pad34[0x42C];
    u8 f460[0x64];
    f32 f4C4;
    u8 pad4C8[0x1C];
    u8 f4E4[0x2AC];
    u128 f790;
    u8 pad7A0[0x20];
    f32 f7C0;
    u8 pad7C4[0x5AC];
    u8 fD70[0x10];
};

extern "C" {
extern u8 gameRandom[];
extern u8 D_00732B10[];
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Random_nextFloat(void *);
u128 butanko_findGround(v4sf *);
u128 enemy_Butanko_getPlayerPoint(void *);
void Puppet_setOptions(Params *, void *, s32, s32);
void EffectHandle_stop(void *, s32);
void enemy_Move_begin(void *, f32, f32, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
void enemy_Butanko_ImpulseWanderContinuation_run(void *, void *, Self *self);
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

/* Lets the exploding kind run to random points near the player until three seconds are over, then queues the end
 * option for its motion and stops the running effect. */
void enemy_Butanko_ImpulseWanderContinuation_run(void *, void *, Self *self)
{
    if (self->f7C0 >= 3.0f) {
        Puppet_setOptions(self->f30, D_00732B10, 0, 0);
        EffectHandle_stop(self->fD70, 1);
        return;
    }
    f32 angle = Random_nextFloat(gameRandom) * 6.283185482f;
    Matrix m = RotY(angle);
    u128 dir = Q(Forward(m));
    dir = Q(__builtin_mips5900_vmulf(15, F(dir), 15.0f, F(dir)));
    dir = Q(__builtin_mips5900_vmulf(15, F(dir), Random_nextFloat(gameRandom), F(dir)));
    v4sf p = __builtin_mips5900_vadd(15, F(enemy_Butanko_getPlayerPoint(self->f10)), F(dir), p);
    self->f790 = butanko_findGround(&p);
    f32 r = self->params->f208 * 0.01745329052f;
    enemy_Move_begin(self->f460, self->params->f200 * 2.0f, self->params->f1F8, r);
    self->f4C4 = 0.5f;
    enemy_ActionMachine_dispatch(self->f4E4, 3);
}
