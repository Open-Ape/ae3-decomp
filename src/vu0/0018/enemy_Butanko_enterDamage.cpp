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

struct Slot {
    u8 pad0[0x20];
    s32 f20;
    s32 f24;
    u8 f28;
    u8 pad29;
    u8 f2A;
};

struct Name {
    s128 a, b;
};

extern u8 enemy_Butanko_DamageKnockbackContinuation_vtable[];
extern s8 D_00732BF0;
extern StepState D_00732BF8;

extern u8 enemy_Thief_DamageKnockbackContinuation_vtable[];
extern s8 D_00732F40;
extern StepState D_00732F48;

struct ActorB {
    u8 pad0[0x20];
    void *body;
    u8 pad24[0x6C];
    Anim *anim;
    u8 pad94[0x29C];
    v4sf direction;
    u8 pad340[0x188];
    s32 first;
    u8 pad4CC[8];
    u8 firstSteps[0xF4];
    Slot slot;
    u8 pad5F4[8];
    s32 second;
    u8 pad600[8];
    u8 secondSteps[0xC];
    u8 timer[0x20];
    s32 third;
    u8 thirdSteps[0x68];
    u8 motion[0x58];
    StepState *current;
    u8 nextSteps[0x28];
    s32 fourth;
    u8 fourthSteps[0x638];
    u8 effect[1];
};

struct ActorC {
    u8 pad0[0x2C];
    void *body;
    u8 pad30[0x70];
    Anim *anim;
    u8 padA4[0x29C];
    v4sf direction;
    u8 pad350[0x148];
    s32 first;
    u8 pad49C[8];
    u8 firstSteps[0xF4];
    Slot slot;
    u8 pad5C4[8];
    s32 second;
    u8 pad5D0[8];
    u8 secondSteps[0xC];
    u8 timer[0x20];
    s32 third;
    u8 thirdSteps[0x18];
    u8 motion[0x58];
    StepState *current;
    u8 nextSteps[0x28];
    s32 fourth;
    u8 fourthSteps[0x10];
};

extern "C" {
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
void enemy_Flash_begin(void *, f32);
void Puppet_setDirection(void *, u128);
void enemy_Knockback_begin(void *, v4sf *, v4sf *, f32, f32, f32, f32, f32, f32);
void *Puppet_getMatrix(void *);
s32 enemyEffect_playWithMatrix(void *, Name *, void *, s32);
extern const Name D_006D1120;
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

/* matching device: inline the same setup for the two actor layouts. */
template <class Actor>
static inline __attribute__((always_inline)) void start(Actor *self, s8 &guard, StepState &state,
                                                       u8 *table)
{
    if (!guard) {
        state.table = table;
        guard = 1;
    }
    u8 *q = self->secondSteps;
    self->fourth = 0;
    enemy_ActionMachine_dispatch(self->fourthSteps, 1);
    self->first = 0;
    enemy_ActionMachine_dispatch(self->firstSteps, 1);
    self->second = 0;
    enemy_ActionMachine_dispatch(q, 1);
    Slot *sl = &self->slot;
    sl->f20 = self->anim->Get(10);
    sl->f24 = 0;
    sl->f28 = 0;
    sl->f2A = 1;
    self->second = 0;
    enemy_ActionMachine_dispatch(q, 3);
    self->third = 0;
    enemy_Flash_begin(self->timer, 0.5f);
    enemy_ActionMachine_dispatch(self->thirdSteps, 3);

    /* matching device: form the pointer to up first to fix the order of the two stack slots. */
    v4sf up;
    v4sf *pu = &up;
    v4sf n;
    v4sf normal = Normalized(self->direction);
    /* matching device: save the normalized vector while its negation stays in VU0. */
    asm("sqc2 %1,%0" : "=m"(n) : "j"(normal));
    Puppet_setDirection(self->body, Q(Neg(normal)));
    Matrix m = RotX(0.7853981853f);
    up = Apply(m, Up());
    v4sf *pn = &n;
    enemy_Knockback_begin(self->motion, pn, pu, 300.0f, 2000.0f, 0.1000000015f, 6.283185482f, 0.0f, 0.0f);
    self->current = &state;
    enemy_ActionMachine_dispatch(self->nextSteps, 3);
}

/* After a hit, stops movement and animation, turns Butanko toward where the hit came from and starts a half-second
 * flash, the knockback with its clip and an effect. */
extern "C" s32 enemy_Butanko_enterDamage(ActorB *self)
{
    start(self, D_00732BF0, D_00732BF8, enemy_Butanko_DamageKnockbackContinuation_vtable);
    Name name = D_006D1120;
    enemyEffect_playWithMatrix(self->effect, &name, Puppet_getMatrix(self->body), 1);
    return 0;
}

/* Stops timer and movement, turns the thief toward the source of the hit, flashes it for half a second and throws it
 * back with the damage motion. */
extern "C" s32 enemy_Thief_enterDamage(ActorC *self)
{
    start(self, D_00732F40, D_00732F48, enemy_Thief_DamageKnockbackContinuation_vtable);
    return 0;
}
