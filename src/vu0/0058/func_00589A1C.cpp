#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the shot setup of this action. */
typedef float Vec __attribute__((vector_size(16)));
struct Shaker;
struct Rig { u8 pad[8]; Shaker *shaker; };
struct Model { u8 pad[4]; Rig *rig; };
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0x2E4 - 0x60];
    Model *model;
    u8 pad2E8[0x3D0 - 0x2E8];
    u8 sound[4];
};
struct Owner;
struct Pose { s128 position, facing; f32 pad20, yaw, pad28, roll; };
struct Shot {
    f32 length, width;
    s32 count;
    bool flagC, flagD, flagE, flagF;
    const char *effect;
    s32 pad[3];
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0xC];
    Pose pose;
    u8 pad60[0x194 - 0x60];
    Owner *owner;
    s32 level;
    bool active, fired;
    u8 pad19E[6];
    s32 frame;
    u8 trail[4];
};
struct Random;

/* matching device: keep the truncation in the FPU. */
static inline f32 truncate(f32 x)
{
    asm("cvt.w.s %0,%1" : "=f"(x) : "f"(x));
    asm("cvt.s.w %0,%1" : "=f"(x) : "f"(x));
    return x;
}
static inline f32 reduce(f32 value, f32 period)
{
    return value - truncate(value / period) * period;
}
/* Wrap an angle to [-pi, pi]. */
static inline f32 wrap(f32 angle)
{
    if (angle < 0.0f)
        return reduce(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    return reduce(angle + 3.1415927f, 6.2831855f) - 3.1415927f;
}
/* matching device: insert Y with pextlw to keep the scalar in its integer register. */
static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}
/* matching device: packed maximum and its low word; the early clobbers keep three registers. */
static inline s32 most(s32 a, s32 b)
{
    s128 low;
    s32 word;
    asm("pmaxw %0,%1,%2" : "=&r"(low) : "r"(a), "r"(b));
    asm("sll %0,%1,0" : "=&r"(word) : "r"(low));
    return word;
}
/* matching device: low word of the vector, then sqrt.s after both latency slots. */
static inline f32 rootX(Vec v)
{
    f32 r;
    asm("sll %0,%1,0" : "=r"(r) : "r"(v));
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(r));
    return r;
}
static inline void turn(f32 &angle) { angle = wrap(0.0f); }
/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");
#ifdef VERSION_SCPS_15096
/* The Japanese version draws its random numbers inline. */
static inline f32 randomBetween(f32 low, f32 high)
{
    Vec v;
    /* matching device: draw the next number (1 to 2) from the VU0 random register, in statement order. */
    asm volatile("vrnext.x %0,R" : "=j"(v));
    v = __builtin_mips5900_vsubbc(1, v, unit, 8, v);
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x * (high - low) + low;
}
#endif
static inline Vec normalize(Vec v, f32 *length)
{
    /* matching device: keep the squared length in vf2. */
    register Vec dot asm("vf2");
    dot = __builtin_mips5900_vmul(15, v, v, v);
    dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
    dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
    f32 inverse = __builtin_mips5900_vrsqrt(unit, 8, dot, 1);
    *length = rootX(dot);
    inverse = __builtin_mips5900_vwaitq(inverse);
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}
}

extern "C" {
extern Random D_00698E48;
f32 func_0036F548(Random *, f32, f32);
void func_003497A8(void *, s32);
void *func_003277E4(Owner *, void *, s128, s128, void *);
void func_00351324(Action *, void *);
void *func_00327A18();
void func_002464B0(Shaker *, void *, f32, f32);

void func_00589A1C(Action *self)
{
    Actor *actor = self->actor;
    Pose *pose = &self->pose;
    turn(pose->yaw);
#ifdef VERSION_SCPS_15096
    pose->roll = randomBetween(-0.52359867f, 0.52359867f);
#else
    pose->roll = func_0036F548(&D_00698E48, -0.52359867f, 0.52359867f);
#endif
    bool fired = self->fired;
    if (!fired) {
        s128 eye = setY(actor->position, actor->height);
        f32 length;
        Shot shot;
        Vec from = *(Vec *)&pose->position;
        /* matching device: move the eye point to vf2. */
        register Vec to asm("vf2") = (Vec)eye;
        Vec gap = __builtin_mips5900_vsub(15, from, to, from);
        /* matching device: keep the source position live past the subtraction. */
        asm("" : "+j"(gap) : "j"(from));
        Vec dir = normalize(gap, &length);
        s128 direction = (s128)dir;
#ifdef VERSION_SCPS_15096
        func_003497A8(actor->sound, 0x2C);
#else
        func_003497A8(actor->sound, 0x2D);
#endif
        shot.flagC = false;
        shot.flagD = false;
        shot.width = 0.22f;
        shot.length = length * 1.3f;
        shot.effect = "fx_pl_hro_getyou_dash";
        shot.count = most(8 - self->level * 2, 0);
        shot.flagE = false;
        shot.flagF = false;
        func_00351324(self, func_003277E4(self->owner, &shot, eye, direction, self->trail));
    }
    self->fired = false;
    self->frame = 0;
    Shaker *shaker = actor->model->rig->shaker;
    func_002464B0(shaker, func_00327A18(), 1.0f, 1.0f);
    self->active = false;
}
}
