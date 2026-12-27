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
    s32 *entries;
    s32 count;
    s32 Get(s32 i) { return i < count ? entries[i] : 0; }
};

struct Slot {
    u8 pad0[0x20];
    s32 item;
    s32 timer;
    bool flag;
    u8 pad29;
    bool active;
};

struct Name {
    s128 a, b;
};

extern "C" {
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
void enemy_Flash_begin(void *, f32);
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

extern s8 D_00734060;
extern StepState D_00734068;
extern u8 ShieldRobot_DamageKnockbackContinuation_vtable[];
extern const Name D_006D34A0, D_006D34C0;
extern "C" void shieldRobot_playSound(const Name *, s128, f32);
extern "C" void shield_Machine_dispatch(void *, s32);
extern "C" void zak_shi_Machine_dispatch(void *, s32);

struct Body { u8 pad[0x40]; s128 position; };

struct Actor {
    u8 pad[0x10];
    Body *body;
    u8 pad14[0x70 - 0x14];
    Anim *anim;
    u8 pad74[0x310 - 0x74];
    v4sf direction;
    u8 pad320[0x10];
    f32 step;
    u8 pad334[0x44A - 0x334];
    u8 flag;
    u8 pad44B[0xD];
    s32 first;
    u8 pad45C[8];
    u8 firstSteps[0x500 - 0x464];
    Slot slot;
    u8 pad52C[8];
    s32 second;
    u8 pad538[8];
    u8 secondSteps[0xC], timer[0x20];
    s32 third;
    u8 thirdSteps[0x10], motion[0x58];
    StepState *current;
    u8 nextSteps[0x28];
    s32 fourth;
    u8 fourthSteps[0x20], initialSteps[0x6C0 - 0x628];
    f32 remaining;
    u8 pad6C4[8];
    f32 elapsed;
    u8 pad6D0[0x8E0 - 0x6D0];
    u8 effect[1];
};

/* matching device: inline the two animation restarts at their call sites. */
static inline __attribute__((always_inline)) void restart(Actor *self, Slot *sl, void *steps)
{
    sl->item = self->anim->Get(10);
    sl->timer = 0;
    sl->flag = false;
    sl->active = true;
    self->second = 0;
    enemy_ActionMachine_dispatch(steps, 3);
}

/* Applies the hit and requests destruction of both robot and shield if life runs out, otherwise starts a flash and
 * knockback. */
extern "C" s32 ShieldRobot_enterDamage(Actor *self, void *other)
{
    if (!D_00734060) {
        D_00734068.table = ShieldRobot_DamageKnockbackContinuation_vtable;
        D_00734060 = 1;
    }
    self->flag = 0;
    void *first = self->firstSteps;
    self->first = 0;
    enemy_ActionMachine_dispatch(first, 1);
    void *second = self->secondSteps;
    Slot *sl = &self->slot;
    self->second = 0;
    enemy_ActionMachine_dispatch(second, 1);
    enemy_ActionMachine_dispatch(self->initialSteps, 1);
    restart(self, sl, second);
    self->remaining -= self->step;
    Name name;
    if (self->remaining <= 0.0f) {
        s128 position = self->body->position;
        name = D_006D34A0;
        shieldRobot_playSound(&name, position, 1.0f);
        self->remaining = 0.0f;
        shield_Machine_dispatch(self->effect, 2);
        zak_shi_Machine_dispatch(other, 2);
    } else {
        s128 position = self->body->position;
        name = D_006D34C0;
        shieldRobot_playSound(&name, position, 1.0f);
        self->fourth = 0;
        enemy_ActionMachine_dispatch(self->fourthSteps, 1);
        self->first = 0;
        enemy_ActionMachine_dispatch(first, 1);
        self->second = 0;
        enemy_ActionMachine_dispatch(second, 1);
        restart(self, sl, second);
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
        self->current = &D_00734068;
        enemy_ActionMachine_dispatch(self->nextSteps, 3);
        self->elapsed = 0.0f;
    }
    return 0;
}
