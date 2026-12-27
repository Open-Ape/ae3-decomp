/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for this instruction order. */
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
static inline v4sf F(u128 a) { return (v4sf)a; }

struct Vec4 {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

/* Layouts inferred from the motion setup and animation table lookups. */
struct StepState {
    void *table;
};

extern u8 enemy_Camera_IdleMoveContinuation_vtable[];
extern s8 D_00733530;
extern StepState D_00733538;

struct Model {
    u8 pad0[0x40];
    v4sf f40;
};

struct Params {
    u8 pad0[0x1C0];
    f32 f1C0;
    u8 pad1C4[0x58];
    f32 f21C;
    f32 f220;
    f32 f224;
    u8 pad228[4];
    f32 f22C;
    f32 f230;
    u8 pad234[4];
    f32 f238;
    u8 pad23C[0x1C];
    s32 f258;
};

struct Anim {
    u8 pad0[0x38];
    s32 *f38;
    s32 f3C;
    s32 Get(s32 i) { return i < f3C ? f38[i] : 0; }
};

struct Self {
    u8 pad0[0x18];
    Params *f18;
    Model *f1C;
    u8 pad20[0x70];
    Anim *f90;
    u8 pad94[0x36C];
    u8 f400[4];
    Model *f404;
    u8 pad408[0x54];
    s32 f45C;
    u8 pad460[4];
    f32 f464;
    u8 f468;
    bool f469;
    u8 pad46A[0xE];
    StepState *f478;
    u8 pad47C[8];
    u8 f484[0x1A4];
    f32 f628;
    f32 f62C;
    f32 f630;
    f32 f634;
    bool f638;
    u8 pad639[0xF];
    u8 *f648;
    bool f64C;
    u8 pad64D[3];
    u8 f650[0x120];
    u128 f770;
};

extern u8 gameRandom[];

extern "C" {
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Random_nextFloat(void *);
u128 cameraEnemy_findGround(v4sf *);
void enemy_Move_begin(void *, f32, f32, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
void Puppet_play(Model *, s32, s32, s32);
s32 enemy_Camera_enterIdle(Self *self);
}

static inline v4sf Apply(const Matrix &m, v4sf p)
{
    v4sf t = p;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), p, 8, t);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline void Setup(Self *s, f32 a, f32 b, f32 c, f32 d, bool e)
{
    s->f628 = a;
    s->f62C = b;
    s->f630 = c;
    s->f634 = d;
    s->f638 = e;
}

/* Configures player detection, probes the ground at a random heading and starts moving toward that point with the
 * walking motion. */
s32 enemy_Camera_enterIdle(Self *self)
{
    if (!D_00733530) {
        D_00733538.table = enemy_Camera_IdleMoveContinuation_vtable;
        D_00733530 = 1;
    }
    StepState &st = D_00733538;
    Params *p = self->f18;
    self->f648 = self->f650;
    Setup(self, p->f21C * 0.01745329052f, p->f220, 40.0f, p->f1C0, p->f258 == 0);
    self->f64C = 0;
    u128 v = (u128)m2c_ee_vec4_bits(0.0f, 0.0f, p->f22C, 1.0f);
    Matrix m = RotY(Random_nextFloat(gameRandom) * 6.283185482f);
    v4sf w = __builtin_mips5900_vadd(15, self->f1C->f40, Apply(m, F(v)), self->f1C->f40);
    self->f770 = cameraEnemy_findGround(&w);
    Params *q = self->f18;
    self->f404 = self->f1C;
    self->f45C = 2;
    self->f469 = 1;
    enemy_Move_begin(self->f400, q->f230, q->f224, q->f238 * 0.01745329052f);
    self->f464 = 0.0f;
    self->f468 = 1;
    self->f478 = &st;
    enemy_ActionMachine_dispatch(self->f484, 3);
    Puppet_play(self->f1C, self->f90->Get(4), 0, 0);
    return 0;
}
