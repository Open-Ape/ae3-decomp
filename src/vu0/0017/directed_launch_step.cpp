/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the two low float words before combining the pairs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the two low float words before combining the pairs. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

/* The guard and table store suggest a local static shared by this step.
   Actor and animation fields are inferred from the loads and state transitions. */
struct StepState {
    void *table;
};

struct Anim {
    u8 pad0[0x38];
    s32 *f38;
    s32 f3C;
    s32 Get(s32 i) { return i < f3C ? f38[i] : 0; }
};

extern "C" {

s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
void Puppet_setDirection(void *, u128);
void enemy_Knockback_begin(void *, v4sf *, v4sf *, f32, f32, f32, f32, f32, f32);
}

static inline v4sf Apply(const Matrix &m, v4sf p)
{
    v4sf t = p;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), p, 8, t);
}

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline v4sf Neg(v4sf a)
{
    v4sf zero = __builtin_mips5900_vsub(15, vz, vz, vz);
    return __builtin_mips5900_vsub(15, zero, a, zero);
}

static inline v4sf Up()
{
    v4sf p;
    /* matching device: reserve a scratch register without a move. The two
       masks overwrite X, Z, W and then Y before any lane is used. */
    asm("" : "=j"(p));
    p = __builtin_mips5900_vsub(13, vz, vz, p);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, p);
}

/* matching device: keep the matrix construction inside each step. */
static inline __attribute__((always_inline)) Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f);
    u128 r1 = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 r2 = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}


extern s8 D_00732148;
extern StepState D_007321E0;
extern u8 GroundContinuation_RecoverAfterKnockback_vtable[];

struct Body { u8 pad[0x10]; void *slot; };

struct Actor {
    u8 pad[0x14];
    Body *body;
    Anim *anim;
    u8 pad1C[0xB6 - 0x1C];
    bool high;
    u8 padB7[0x330 - 0xB7];
    v4sf direction;
};

struct Slot {
    void *base;
    Body *body;
    u8 data[0x18];
    s32 item, timer;
    u8 flag, pad29, active;
};
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 padC[0x14];
    Slot slot;
    u8 pad4C[0x210 - 0x4C];
    u8 motion[0x42C - 0x210];
    s32 state;
    u8 pad430[0x48C - 0x430];
    StepState *current;
    u8 pad490[0x4C8 - 0x490];
    u8 steps[0x51C - 0x4C8];
    u8 nextSteps[1];
};

/* matching device: inline both rotations with the angle and turn limit for each path. */
template <bool High>
static inline __attribute__((always_inline)) void launch(Self *self, Actor *actor)
{
    /* matching device: form the pointer to up first to fix the order of the two stack slots. */
    v4sf up;
    v4sf *pu = &up;
    v4sf n;
    v4sf normal = Normalized(actor->direction);
    /* matching device: save the direction before computing the negated vector. */
    asm("sqc2 %1,%0" : "=m"(n) : "j"(normal));
    Puppet_setDirection(actor->body, Q(Neg(normal)));
    Matrix m = RotX(High ? 1.413716674f : 0.7853981853f);
    up = Apply(m, Up());
    v4sf *pn = &n;
    enemy_Knockback_begin(self->motion, pn, pu, 300.0f, 2000.0f, 0.1f, High ? 9.424777985f : 6.283185482f, 0.0f, 0.0f);
}

/* Turns the body, starts its motion with one of two launch angles and begins the next animation. */
extern "C" void GroundContinuation_KnockbackAfterVibration_run(s32, s32, Self *self)
{
    if (!D_00732148) {
        D_007321E0.table = GroundContinuation_RecoverAfterKnockback_vtable;
        D_00732148 = 1;
    }
    Actor *actor = self->actor;
    if (actor->high)
        launch<true>(self, actor);
    else
        launch<false>(self, actor);
    self->current = &D_007321E0;
    enemy_ActionMachine_dispatch(self->nextSteps, 3);
    Actor *owner = self->actor;
    Anim *anim = owner->anim;
    Body *body = owner->body;
    body->slot = self->slot.data;
    self->slot.body = body;
    Slot *slot = &self->slot;
    slot->item = anim->Get(10);
    slot->timer = 0;
    slot->flag = 0;
    slot->active = 1;
    self->state = 0;
    enemy_ActionMachine_dispatch(self->steps, 3);
}
