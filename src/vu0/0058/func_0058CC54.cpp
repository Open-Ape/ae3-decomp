#include "common.h"
#include "m2c_ee_packed.h"

namespace {
typedef float Vec __attribute__((vector_size(16)));

/* Offsets inferred from the two actors, their motion tracks and the shared parry states. */
struct VectorTrack { f32 time, duration; s32 curve, pad; u128 value, start, end; };
struct ScalarTrack { f32 time, duration; s32 curve; f32 value, start, end; };
struct Track { VectorTrack path; ScalarTrack height; };
struct Actor {
    u8 pad[0x200];
    Track velocity;
    u8 pad260[0x460 - 0x260];
    f32 scale;
    u8 pad464[0x680 - 0x464];
    Vec target;
};
struct Owner { u8 pad[4]; Actor *actor; };
struct Handle { u16 id, generation; };
struct Effect { u8 pad[0x30]; u128 position; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Owner *owner;
    void (Action::*update)();
    u8 pad38[8];
    Vec direction;
    s32 count;
    u8 pad54[0xC];
    Handle shield, guard;
};

/* matching device: vf0 supplies the constant one for the reciprocal length. */
register Vec unit asm("vf0");

static inline Vec normalize(Vec v)
{
    /* matching device: the result is written over the squared length, which sets its register. */
    Vec dot = __builtin_mips5900_vmul(15, v, v, v);
    dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
    dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dot, 1));
    dot = __builtin_mips5900_vmulf(15, v, inv, dot);
    return dot;
}

static inline u128 withY(u128 v, f32 y)
{
    u128 xy;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline u128 withW(u128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}
}

struct State;
extern "C" {
extern void (Action::*const D_0070BB50)();
void func_0058D0AC(Action *);
State *func_0033CD88(Actor *, s32);
f32 func_0044C3A8(u128);
Effect *func_001652A8(Handle *);
Vec *func_00344E88(Actor *);
u128 func_0044BD3C(f32, f32, f32, f32);
u128 func_00468E24(Vec *, u128);
u128 func_0047DACC(u128, f32);
u128 func_0044C3C8(u128, f32);
s32 func_003439A0(Actor *, s32);
State *func_00351218(Action *);
}

static inline void setVelocity(Actor *actor, u128 v)
{
    u128 flat = withY(v, 0.0f);
    actor->velocity.path.value = flat;
    actor->velocity.path.end = flat;
    actor->velocity.path.start = flat;
    actor->velocity.path.time = actor->velocity.path.duration = 0.0f;
    f32 y = func_0044C3A8(v);
    actor->velocity.height.value = y;
    actor->velocity.height.end = y;
    actor->velocity.height.start = y;
    actor->velocity.height.time = actor->velocity.height.duration = 0.0f;
}

/* The point halfway between the hand, moved ahead by one step, and the target. */
static inline u128 guardPoint(Actor *actor)
{
    Vec *matrix = func_00344E88(actor);
    Vec point = (Vec)func_00468E24(matrix, func_0044BD3C(2.5f, 13.0f, 8.0f, 1.0f));
    f32 height = actor->velocity.height.value;
    Vec step = (Vec)func_0047DACC(actor->velocity.path.value, height);
    step = __builtin_mips5900_vmulf(15, step, actor->scale, step);
    point = __builtin_mips5900_vadd(15, point, step, point);
    Vec target = __builtin_mips5900_vmulf(15, actor->target, 0.5f, actor->target);
    point = __builtin_mips5900_vmulf(15, point, 0.5f, point);
    point = __builtin_mips5900_vadd(15, point, target, point);
    return func_0044C3C8((u128)point, 1.0f);
}

/* Holds the guard: slides along its direction and keeps both effects between the two actors. */
extern "C" State *func_0058CC54(Action *self)
{
    Actor *actor = self->actor;
    func_0058D0AC(self);
    State *next;
    if (--self->count <= 0) {
        next = func_0033CD88(actor, 10);
    } else {
        Vec velocity = normalize(self->direction);
        velocity = __builtin_mips5900_vmulf(15, velocity, 90.0f, velocity);
        setVelocity(actor, (u128)velocity);
        func_001652A8(&self->shield)->position = withW(guardPoint(self->owner->actor), 1.0f);
        func_001652A8(&self->guard)->position = withW(guardPoint(self->owner->actor), 1.0f);
        if (func_003439A0(actor, 2)) {
            self->update = D_0070BB50;
            next = func_00351218(self);
        } else {
            next = 0;
        }
    }
    return next;
}
