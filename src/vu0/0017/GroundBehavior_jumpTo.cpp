/* matching device: -mvu0-use-vf1-vf31 for the position arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the two motion updates; shared with GroundBehavior_startPatrol. */
struct Body {
    u8 pad[0x40];
    s128 position;
};
struct Actor {
    u8 pad[0x14];
    Body *body;
};
struct Handler { const void *vt; };
struct Guard { s8 done; };
struct Motion {
    void *vt;
    Body *body;
    u8 pad08[0x18];
    s128 target;
    u8 pad30[4];
    Handler *handler;
    u8 pad38[0x20];
    f32 reach;
    s32 mode;
    f32 elapsed, duration;
    bool flag, enabled;
    f32 progress;
};
struct Vertical {
    void *vt;
    Body *body;
    u8 pad08[0x14];
    f32 duration;
};
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x50 - 0xC];
    Motion motion;
    Vertical vertical;
    u8 padE0[0x4D4 - 0xE0];
    s32 steps[3], verticalSteps[3];
};

extern "C" {
extern const void *enemy_MoveGuide_vtable;
extern Guard D_0072C830;
extern Handler D_0072C998;
s32 enemy_ActionMachine_dispatch(void *, s32);
void enemy_Jump_begin(Vertical *, s32, f32, f32, f32, f32);
void enemy_Move_begin(Motion *, f32, f32, f32);
}

static inline f32 X(Vec v)
{
    f32 f;
    /* matching device: extract the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 Y(s128 v)
{
    return X((Vec)m2c_ee_prot3w(v));
}

static inline Vec Flat(Vec v, f32 y)
{
    s128 xy;
    /* matching device: interleave the scalar with the low word of the vector. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), xy);
}

static inline Vec Dot(Vec a, Vec b)
{
    Vec sum = __builtin_mips5900_vmul(15, a, b, a);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    return __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
}

static inline Handler *fallback()
{
    if (!D_0072C830.done) {
        D_0072C830.done = 1;
        D_0072C998.vt = &enemy_MoveGuide_vtable;
    }
    return &D_0072C998;
}

/* Starts a jump of the given height towards the target. */
extern "C" void GroundBehavior_jumpTo(Self *self, s128 target, bool activate, f32 height)
{
    enemy_ActionMachine_dispatch(self->verticalSteps, 1);
    f32 y = Y(target);
    self->vertical.body = self->actor->body;
    enemy_Jump_begin(&self->vertical, 0, Y(self->actor->body->position), y, height, 196.0f);
    Vec delta = __builtin_mips5900_vsub(15, (Vec)target, (Vec)self->actor->body->position, (Vec)target);
    f32 duration = self->vertical.duration;
    Vec flat = Flat(delta, 0.0f);
    f32 speed = __builtin_sqrtf(X(Dot(flat, flat))) / duration;
    Motion *motion = &self->motion;
    self->motion.handler = fallback();
    self->motion.enabled = true;
    self->motion.mode = 2;
    self->motion.body = self->actor->body;
    enemy_Move_begin(motion, speed, 0.0f, 0.0f);
    self->motion.target = target;
    self->motion.elapsed = 0.0f;
    self->motion.progress = 0.0f;
    self->motion.reach = 1000.0f;
    self->motion.duration = duration;
    self->motion.flag = false;
    if (activate) {
        enemy_ActionMachine_dispatch(self->steps, 3);
        enemy_ActionMachine_dispatch(self->verticalSteps, 3);
        /* matching device: keeps the last call from becoming a tail jump. */
        __asm__("");
    }
}
