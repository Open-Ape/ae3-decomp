/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant lanes. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct NamePair { Name first, second; };

/* Layouts inferred from the clip choice, the turn and the mover reset. */
struct Handler { const void *table; };
struct Settings { u8 pad[0x1F8]; f32 acceleration, unk1FC, speed, unk204, turn; };
struct Model { u8 pad[0x40]; Vec position, direction; };
struct Mover {
    u8 pad0[0x5C];
    s32 mode;
    f32 unk60, unk64;
    bool unk68, unk69, unk6A, unk6B;
    u8 pad6C[0xC];
    Handler *handler;
    u8 pad7C[8];
    u8 steps[0x20];
};
struct State {
    u8 pad[0x1C];
    const NamePair *clips;
    void *item;
    s32 timer;
    bool flag, pad29, active;
};
struct Brain {
    struct Ops { void *unk0, *unk4; s32 (*mode)(Brain *); } *ops;
};
struct Sensor { void *unused; Brain *brain; };
struct Actor {
    u8 pad0[0x34];
    Settings *settings;
    Model *model;
    u8 pad3C[0x350 - 0x3C];
    Vec facing;
    u8 pad360[0x430 - 0x360];
    Mover mover;
    u8 pad4D4[0x640 - 0x4D4];
    State state;
    u8 pad66C[8];
    Handler *handler;
    u8 pad678[8];
    u8 steps[0x71C - 0x680];
    Sensor sensor;
    u8 pad724[0x790 - 0x724];
    Vec goal;
    u8 pad7A0[0x14];
    f32 delay;
    u8 pad7B8[0xC];
    bool behind;
    u8 pad7C5[0x1A98 - 0x7C5];
    bool tracking;
};

extern "C" {
extern const void *enemy_MonkeyRobot_DamageAnimContinuation_vtable;
extern s8 D_007349B0;
extern Handler D_007349B8;
extern const NamePair D_00734320[1], D_00734360[3], D_00734420[3];
s32 enemy_ActionMachine_dispatch(void *, s32);
void enemy_Move_begin(Mover *, f32, f32, f32);
void Puppet_setDirection(Model *, Vec);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 k)
{
    Vec result = __builtin_mips5900_vmulf(15, v, k, v);
    return result;
}
static inline Vec negated(Vec a)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, a, zero);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 result;
    /* matching device: extract the low word of the sum. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(d));
    return result;
}

/* Replaces the Y lane while keeping X, Z and W. */
static inline Vec withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline s32 mode(const Sensor *sensor, Brain *brain) { return sensor->brain->ops->mode(brain); }

static inline void start(State *state, const NamePair *clips)
{
    state->clips = clips;
    state->timer = 0;
    state->flag = false;
    state->active = false;
}

/* Starts the charge: picks the clips by the side the target is on and aims the mover 1000 units ahead. */
extern "C" s32 enemy_MonkeyRobot_enterDamage(Actor *self)
{
    if (!D_007349B0) {
        D_007349B8.table = &enemy_MonkeyRobot_DamageAnimContinuation_vtable;
        D_007349B0 = 1;
    }
    self->tracking = false;
    self->mover.handler = 0;
    enemy_ActionMachine_dispatch(self->mover.steps, 1);
    self->handler = 0;
    enemy_ActionMachine_dispatch(self->steps, 1);
    bool ahead = dot(self->model->direction, normalized(self->facing)) > 0.0f;
    Sensor *sensor = &self->sensor;
    if (mode(sensor, self->sensor.brain) == 3) {
        start(&self->state, ahead ? D_00734420 : D_00734360);
    } else {
        self->state.clips = D_00734320;
        self->state.timer = 0;
        self->state.flag = false;
        self->state.active = false;
    }
    self->handler = &D_007349B8;
    enemy_ActionMachine_dispatch(self->steps, 3);
    if (mode(sensor, self->sensor.brain) == 3) {
        f32 none;
        /* matching device: hold the zero in a saved float register; it clears Y here and a mover field below. */
        asm volatile("mtc1 $0,%0" : "=f"(none));
        Vec dir = normalized(withY(self->facing, none));
        f32 reach = 1000.0f;
        /* matching device: a second reference gives the reach f20 and the zero f21. */
        asm("" : "+f"(reach));
        Model *model = self->model;
        self->goal = add(model->position, scale(dir, reach));
        Puppet_setDirection(model, ahead ? dir : negated(dir));
        self->mover.unk69 = true;
        self->mover.mode = 2;
        Settings *settings = self->settings;
        f32 turn = settings->turn * 0.0174532905f;
        f32 speed = settings->speed * reach;
        f32 acceleration = settings->acceleration * reach;
        enemy_Move_begin(&self->mover, speed, acceleration, turn);
        self->mover.unk64 = none;
        self->mover.unk69 = false;
        self->mover.unk68 = false;
        self->mover.handler = 0;
        enemy_ActionMachine_dispatch(self->mover.steps, 3);
    }
    self->behind = false;
    self->delay = 3.0f;
    return 0;
}
