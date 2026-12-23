#include "common.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the shot and flight states of this actor. */
typedef float Vec __attribute__((vector_size(16)));
struct Tween {
    f32 time, duration;
    f32 (*curve)(f32);
    s32 active;
    f32 value, from, to;
};
struct Timer {
    f32 time, length;
    f32 (*curve)(f32);
    f32 start, end, value;
};
struct Handler { s32 fn, delta; };
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0xD0 - 0x60];
    s128 offset;
    s128 facing;
    u8 padF0[0x160 - 0xF0];
    Tween lean, turn;
    u8 pad198[0x300 - 0x198];
    Vec ground;
};
struct Target {
    u8 pad[0x200];
    u8 data[0x40];
    Timer second;
};
struct Link { u8 pad[0x38]; Target *target; };
struct State { u8 pad[0x10]; s128 name; };
struct Self {
    u8 pad[0x20];
    Actor *actor;
    State *state;
    u8 pad28[4];
    Link *link;
    Handler next;
    f32 blend;
};

/* matching device: vf0 is the unused accumulator operand. */
register Vec unit asm("vf0");

extern "C" {
extern const s128 D_0070D590, D_0070D5A0;
extern const Handler D_0070D5B0;
extern f32 D_00635488;
f32 func_00331948(f32 *);
f32 func_003318A0(f32 *, f32);
void func_00596A34(Target *, u8);
s32 func_003439A0(Actor *, s32);
s128 func_003451A0(Actor *);
f32 func_0057F63C(f32);
f32 func_0057F64C(f32);
void func_003319A4(void *, s128, f32 (*)(f32), f32);
s32 func_00351218(Self *);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: extract the signed low word. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline f32 getZ(s128 v) { return getX(m2c_ee_pcpyud(v, 0)); }

/* Replace Y, preserving X and the upper pair. */
static inline s128 setY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert Y while retaining the low word of the input. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline s32 differ(s128 a, s128 b)
{
    s128 mask = m2c_ee_pceqw(a, b);
    s32 differs;
    /* matching device: reduce the four lane masks to a single flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltu %0,$0,%0" : "=r"(differs) : "r"(mask));
    return differs;
}

static inline s128 cross(s128 a, s128 b)
{
    Vec r = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
    return (s128)r;
}

static inline s128 subtract(s128 a, Vec b)
{
    Vec r = __builtin_mips5900_vsub(15, (Vec)a, b, unit);
    return (s128)r;
}

/* matching device: preserve operand order in the scalar minimum. */
static inline f32 least(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline void startTurn(Actor *actor, f32 to, f32 duration, f32 (*curve)(f32))
{
    f32 zero = 0.0f;
    actor->turn.time = zero;
    actor->turn.to = to;
    actor->turn.duration = duration;
    actor->turn.from = actor->turn.value;
    actor->turn.time = least(actor->turn.time, duration);
    actor->turn.curve = curve;
}

static inline void startLean(Actor *actor, f32 to, f32 duration, f32 (*curve)(f32))
{
    f32 zero = 0.0f;
    actor->lean.time = zero;
    actor->lean.to = to;
    actor->lean.duration = duration;
    actor->lean.from = actor->lean.value;
    actor->lean.time = least(actor->lean.time, duration);
    actor->lean.curve = curve;
}

extern "C" s32 func_00596680(Self *self)
{
    Actor *actor = self->actor;
    actor->offset = m2c_ee_vec4_bits(0.0f, 14.0f, 0.0f, 0.0f);
    func_00331948(&self->blend);
    if (!(func_003318A0(&self->blend, self->blend) < 0.75f) && func_003318A0(&self->blend, self->blend) == 1.0f)
        func_00596A34(self->link->target, 1);
    if (func_003439A0(actor, 2)) {
        s128 v = func_003451A0(actor);
        s128 facing = actor->facing;
        bool left = getY(cross(v, facing)) < 0.0f;
        startTurn(actor, left ? -0.872664511f : 0.872664511f, 1.5f, func_0057F63C);
        s128 side = m2c_ee_vec4_bits(getZ(v), 0.0f, -getX(v), 0.0f);
        bool ahead = getY(cross(side, facing)) < 0.0f;
        startLean(actor, ahead ? 0.261799335f : -1.39626324f, 1.2f, func_0057F63C);
    } else {
        startTurn(actor, 0.0f, 1.0f, func_0057F63C);
        startLean(actor, 0.0f, 0.8f, func_0057F63C);
    }
    State *state = self->state;
    if (state && differ(state->name, D_0070D590) && differ(state->name, D_0070D5A0)) {
        Target *target = self->link->target;
        if (target) {
            func_003319A4(target->data, 0, func_0057F64C, D_00635488 * 20.0f);
            f32 length = D_00635488 * 20.0f;
            f32 zero = 0.0f;
            target->second.time = zero;
            target->second.start = 1.5f;
            target->second.end = 1.5f;
            target->second.value = zero;
            target->second.length = length;
            target->second.time = least(target->second.time, length);
            target->second.curve = func_0057F64C;
        }
    }
    if (!func_003439A0(actor, 9) || getY(subtract(setY(actor->position, actor->height), actor->ground)) < 1.0f) {
        self->next.fn = D_0070D5B0.fn;
        self->next.delta = D_0070D5B0.delta;
        /* matching device: the local reference keeps the last call from becoming a tail jump. */
        const s32 &value = func_00351218(self);
        return value;
    }
    return 0;
}
